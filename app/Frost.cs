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
            public Func<bool> SeeThrough;
            public Action<bool> Pages;   // спрятать или вернуть то, что рисуется поверх всего (страницы WebView2)
            public bool Busy, Frozen;
        }

        static readonly ConditionalWeakTable<Window, State> all = new ConditionalWeakTable<Window, State>();

        [StructLayout(LayoutKind.Sequential)] struct POINT { public int X, Y; }
        [DllImport("user32.dll")] static extern IntPtr WindowFromPoint(POINT p);
        [DllImport("user32.dll")] static extern IntPtr GetAncestor(IntPtr h, int flags);
        [DllImport("gdi32.dll")] static extern bool DeleteObject(IntPtr handle);

        /// <summary>Вызывается в конструкторе окна, когда содержимое уже задано.</summary>
        public static void Attach(Window w, Func<bool> seeThrough, Action<bool> pages = null)
        {
            var content = (UIElement)w.Content;
            w.Content = null;
            var s = new State { Root = new Grid(), Picture = new Image { Stretch = Stretch.Fill, Visibility = Visibility.Collapsed, IsHitTestVisible = false, SnapsToDevicePixels = true }, SeeThrough = seeThrough, Pages = pages };
            RenderOptions.SetBitmapScalingMode(s.Picture, BitmapScalingMode.NearestNeighbor);
            s.Root.Children.Add(content);
            // на холсте размеры задаются явно: иначе WPF ужимает увеличенное окно до размеров экрана
            var cover = new Canvas { IsHitTestVisible = false };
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
        }

        // Само окно не трогаем: раньше оно на это время увеличивалось под нарисованную тень,
        // и в начале и в конце анимации было видно, как оно дёргается. Тень в полёте рисует сам Dock.
        internal static async Task Thaw(Window w)
        {
            if (!all.TryGetValue(w, out var s) || !s.Frozen) return;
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
