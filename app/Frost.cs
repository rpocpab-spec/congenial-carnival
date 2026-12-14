using System;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Interop;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace MacExplorer
{
    /// <summary>
    /// Размытие за окном рисует Windows, и в снимок, из которого MyDockFinder делает анимацию, оно не попадает.
    /// Поэтому перед сворачиванием окно само снимает себя с экрана (вместе с настоящим размытием) и кладёт снимок
    /// поверх содержимого. Когда окно вернулось на место, снимок убирается.
    /// </summary>
    static class Frost
    {
        sealed class State
        {
            public Grid Root;
            public Image Picture;
            public UIElement Content;
            public Grid Shade;           // тень вокруг снимка
            public int Grown;            // на сколько пикселей окно увеличено под тень
            public Brush Background;
            public Color Backing;
            public Thickness Glass;
            public Func<bool> SeeThrough;
            public Action<bool> Pages;   // спрятать или вернуть то, что рисуется поверх всего (страницы WebView2)
            public bool Busy, Frozen;
        }

        static readonly ConditionalWeakTable<Window, State> all = new ConditionalWeakTable<Window, State>();

        [StructLayout(LayoutKind.Sequential)] struct POINT { public int X, Y; }
        [DllImport("user32.dll")] static extern IntPtr WindowFromPoint(POINT p);
        [DllImport("user32.dll")] static extern IntPtr GetAncestor(IntPtr h, int flags);
        [DllImport("gdi32.dll")] static extern bool DeleteObject(IntPtr handle);
        [StructLayout(LayoutKind.Sequential)] struct RECT { public int Left, Top, Right, Bottom; }
        [StructLayout(LayoutKind.Sequential)] struct MARGINS { public int Left, Right, Top, Bottom; }
        [StructLayout(LayoutKind.Sequential)] struct ACCENT { public int State, Flags, Color, Animation; }
        [StructLayout(LayoutKind.Sequential)] struct COMPOSITION { public int Attribute; public IntPtr Data; public int Size; }
        [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int height, uint flags);
        [DllImport("user32.dll")] static extern uint GetDpiForWindow(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsZoomed(IntPtr h);
        [DllImport("user32.dll")] static extern int SetWindowCompositionAttribute(IntPtr h, ref COMPOSITION data);
        [DllImport("dwmapi.dll")] static extern int DwmSetWindowAttribute(IntPtr h, int attr, ref int value, int size);
        [DllImport("dwmapi.dll")] static extern int DwmExtendFrameIntoClientArea(IntPtr h, ref MARGINS m);

        /// <summary>Вызывается в конструкторе окна, когда содержимое уже задано.</summary>
        public static void Attach(Window w, Func<bool> seeThrough, Action<bool> pages = null)
        {
            var content = (UIElement)w.Content;
            w.Content = null;
            var s = new State { Root = new Grid(), Picture = new Image { Stretch = Stretch.Fill, Visibility = Visibility.Collapsed, IsHitTestVisible = false, SnapsToDevicePixels = true }, SeeThrough = seeThrough, Pages = pages };
            RenderOptions.SetBitmapScalingMode(s.Picture, BitmapScalingMode.NearestNeighbor);
            s.Content = content;
            s.Shade = new Grid { Visibility = Visibility.Collapsed, IsHitTestVisible = false };
            s.Root.Children.Add(content);
            // на холсте размеры задаются явно: иначе WPF ужимает увеличенное окно до размеров экрана
            var cover = new Canvas { IsHitTestVisible = false };
            cover.Children.Add(s.Shade);
            cover.Children.Add(s.Picture);
            s.Root.Children.Add(cover);
            w.Content = s.Root;
            all.Add(w, s);
            // если окно почему-то осталось на экране замороженным, первый же щелчок его оживляет
            w.PreviewMouseDown += async (a, b) => { if (s.Frozen && !s.Busy && w.WindowState != WindowState.Minimized) await Thaw(w); };
            w.SourceInitialized += (a, b) => HwndSource.FromHwnd(new WindowInteropHelper(w).Handle).AddHook(
                (IntPtr h, int msg, IntPtr wp, IntPtr lp, ref bool handled) =>
                {
                    if (msg == 0x0112) Shadow.Note("syscommand " + (wp.ToInt64() & 0xFFF0).ToString("X"));
                    // сворачивание из панели задач, дока или с клавиатуры
                    if (msg == 0x0112 && (wp.ToInt64() & 0xFFF0) == 0xF020 && !s.Frozen && seeThrough()) { handled = true; Minimize(w); }
                    return IntPtr.Zero;
                });
            w.StateChanged += async (a, b) =>
            {
                Shadow.Note("state " + w.WindowState + (s.Frozen ? " frozen" : ""));
                if (w.WindowState == WindowState.Minimized || !s.Frozen) return;
                await Task.Delay(900);   // окно ещё «летит» из Dock
                if (w.WindowState != WindowState.Minimized) await Thaw(w);
            };
        }

        public static bool IsFrozen(Window w) => all.TryGetValue(w, out var s) && s.Frozen;

        public static async void Minimize(Window w)
        {
            if (!all.TryGetValue(w, out var s)) { w.WindowState = WindowState.Minimized; return; }
            if (s.Busy || w.WindowState == WindowState.Minimized) return;
            s.Busy = true;
            try
            {
                if (!s.Frozen) await Freeze(w);
                w.WindowState = WindowState.Minimized;
            }
            finally { s.Busy = false; }
        }

        /// <summary>Кладёт поверх окна его собственный снимок с экрана.</summary>
        internal static async Task Freeze(Window w)
        {
            if (!all.TryGetValue(w, out var s) || !s.SeeThrough()) return;
            BitmapSource shot = null;
            try { shot = Grab(w, s.Root); }
            catch (Exception e) { Shadow.Note("frost grab failed " + e.Message); }   // экран снять нельзя (заблокирован) — сворачиваемся как есть
            if (shot == null) { Shadow.Note("frost skipped: no picture"); return; }
            Shadow.Note("frost frozen");
            s.Frozen = true;
            s.Picture.Source = shot;
            s.Picture.Width = s.Root.ActualWidth;
            s.Picture.Height = s.Root.ActualHeight;
            s.Picture.Visibility = Visibility.Visible;
            await Task.Delay(30);
            s.Pages?.Invoke(true);
            await Task.Delay(40);
            var h = new WindowInteropHelper(w).Handle;
            if (IsZoomed(h)) return;   // развёрнутому на весь экран тень не нужна
            Grow(w, s, h);
            await Task.Delay(90);
        }

        // Тень лежит отдельным окном, и в анимацию она не попадает. Поэтому окно на это время само становится
        // больше, прозрачным вокруг, и рисует тень вокруг своего снимка: из Dock оно вылетает уже с тенью.
        static void Grow(Window w, State s, IntPtr h)
        {
            var dpi = GetDpiForWindow(h);
            int m = (int)Math.Round(Shadow.Room * dpi / 96.0);
            var room = m * 96.0 / dpi;
            GetWindowRect(h, out var r);
            double width = s.Picture.Width, height = s.Picture.Height;
            s.Grown = m;
            Shadow.Of(w)?.Hold(true);

            if (s.Shade.Children.Count == 0) s.Shade.Children.Add(Shadow.Painted());
            s.Content.Visibility = Visibility.Hidden;
            s.Shade.Visibility = Visibility.Visible;
            Canvas.SetLeft(s.Picture, room);
            Canvas.SetTop(s.Picture, room);
            s.Shade.Width = width + 2 * room;
            s.Shade.Height = height + 2 * room;
            s.Picture.Clip = new RectangleGeometry(new Rect(0, 0, width, height), 8, 8);

            var target = HwndSource.FromHwnd(h).CompositionTarget;
            s.Background = w.Background;
            s.Backing = target.BackgroundColor;
            w.Background = Brushes.Transparent;
            target.BackgroundColor = Colors.Transparent;
            var chrome = System.Windows.Shell.WindowChrome.GetWindowChrome(w);
            if (chrome != null) { s.Glass = chrome.GlassFrameThickness; chrome.GlassFrameThickness = new Thickness(0); }
            var none = new MARGINS();
            DwmExtendFrameIntoClientArea(h, ref none);
            Look(h, 1, 1, unchecked((int)0xFFFFFFFE));
            Frame(h, false);   // иначе Windows обводит увеличенное окно тонкой рамкой, и она летит вместе с анимацией
            Accent(h, 2);
            SetWindowPos(h, IntPtr.Zero, r.Left - m, r.Top - m, r.Right - r.Left + 2 * m, r.Bottom - r.Top + 2 * m, 0x0004 | 0x0010 | 0x0400);
        }

        static void Shrink(Window w, State s, IntPtr h)
        {
            int m = s.Grown;
            s.Grown = 0;
            GetWindowRect(h, out var r);
            SetWindowPos(h, IntPtr.Zero, r.Left + m, r.Top + m, r.Right - r.Left - 2 * m, r.Bottom - r.Top - 2 * m, 0x0004 | 0x0010 | 0x0400);
            Accent(h, 0);
            w.Background = s.Background;
            HwndSource.FromHwnd(h).CompositionTarget.BackgroundColor = s.Backing;
            var chrome = System.Windows.Shell.WindowChrome.GetWindowChrome(w);
            if (chrome != null) chrome.GlassFrameThickness = s.Glass;
            Frame(h, true);
            Look(h, 3, 0, unchecked((int)0xFFFFFFFF));
            s.Shade.Visibility = Visibility.Collapsed;
            Canvas.SetLeft(s.Picture, 0);
            Canvas.SetTop(s.Picture, 0);
            s.Picture.Clip = null;
            s.Content.Visibility = Visibility.Visible;
        }

        /// <summary>Системная рамка окна: тонкая обводка и узкая тень Windows.</summary>
        static void Frame(IntPtr h, bool on)
        {
            int policy = on ? 2 : 1;   // DWMNCRP_ENABLED / DWMNCRP_DISABLED
            DwmSetWindowAttribute(h, 2, ref policy, 4);
        }

        /// <summary>Размытие, скругление углов и обводка окна.</summary>
        static void Look(IntPtr h, int backdrop, int corners, int border)
        {
            DwmSetWindowAttribute(h, 38, ref backdrop, 4);
            DwmSetWindowAttribute(h, 33, ref corners, 4);
            DwmSetWindowAttribute(h, 34, ref border, 4);
        }

        static void Accent(IntPtr h, int state)
        {
            var accent = new ACCENT { State = state, Flags = 2 };
            var data = Marshal.AllocHGlobal(Marshal.SizeOf(typeof(ACCENT)));
            Marshal.StructureToPtr(accent, data, false);
            var request = new COMPOSITION { Attribute = 19, Data = data, Size = Marshal.SizeOf(typeof(ACCENT)) };
            SetWindowCompositionAttribute(h, ref request);
            Marshal.FreeHGlobal(data);
        }

        internal static async Task Thaw(Window w)
        {
            if (!all.TryGetValue(w, out var s) || !s.Frozen) return;
            if (s.Grown > 0)
            {
                var h = new WindowInteropHelper(w).Handle;
                // сначала отдельная тень встаёт на место, и только потом убирается нарисованная — без провала между ними
                GetWindowRect(h, out var r);
                Shadow.Of(w)?.Take(r.Left + s.Grown, r.Top + s.Grown, r.Right - s.Grown, r.Bottom - s.Grown);
                await Task.Delay(16);
                Shrink(w, s, h);
                Backdrop.KeepBackdrop(w);
            }
            s.Pages?.Invoke(false);
            await Task.Delay(90);
            s.Picture.Visibility = Visibility.Collapsed;
            s.Picture.Source = null;
            s.Frozen = false;
        }

        static BitmapSource Grab(Window w, FrameworkElement root)
        {
            var a = root.PointToScreen(new Point());
            var b = root.PointToScreen(new Point(root.ActualWidth, root.ActualHeight));
            int x = (int)Math.Round(a.X), y = (int)Math.Round(a.Y), width = (int)Math.Round(b.X) - x, height = (int)Math.Round(b.Y) - y;
            if (width < 1 || height < 1) return null;
            // окно должно быть сверху, иначе в снимок попадёт чужое
            var me = new WindowInteropHelper(w).Handle;
            foreach (var (fx, fy) in new[] { (0.5, 0.5), (0.1, 0.1), (0.9, 0.1), (0.1, 0.85), (0.9, 0.85) })
                if (GetAncestor(WindowFromPoint(new POINT { X = x + (int)(width * fx), Y = y + (int)(height * fy) }), 3) != me) return null;
            using var bitmap = new System.Drawing.Bitmap(width, height);
            using (var g = System.Drawing.Graphics.FromImage(bitmap)) g.CopyFromScreen(x, y, 0, 0, bitmap.Size);
            var h = bitmap.GetHbitmap();
            try
            {
                var result = Imaging.CreateBitmapSourceFromHBitmap(h, IntPtr.Zero, Int32Rect.Empty, BitmapSizeOptions.FromEmptyOptions());
                result.Freeze();
                return result;
            }
            finally { DeleteObject(h); }
        }
    }
}
