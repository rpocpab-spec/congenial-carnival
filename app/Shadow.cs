using System;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Interop;
using System.Windows.Media;
using System.Windows.Media.Effects;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace MacExplorer
{
    /// <summary>
    /// Большая мягкая тень macOS. Windows даёт только узкую, поэтому под окном лежит отдельное прозрачное окно
    /// с нарисованной тенью: мышь проходит сквозь него, в Alt+Tab и на панели задач его нет.
    /// У неактивного окна тень меньше и бледнее.
    /// </summary>
    sealed partial class Shadow
    {
        /// <summary>Само окно-тень: ему своя тень не нужна.</summary>
        sealed class Sheet : Window { }
        static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Window, Shadow> all = new System.Runtime.CompilerServices.ConditionalWeakTable<Window, Shadow>();
        static bool watching;

        public static Shadow Of(Window w) => all.TryGetValue(w, out var s) ? s : null;

        /// <summary>Тень получают все окна программы, в том числе окна настроек и диалоги.</summary>
        public static void Watch()
        {
            if (watching) return;
            watching = true;
            EventManager.RegisterClassHandler(typeof(Window), FrameworkElement.LoadedEvent, new RoutedEventHandler((s, e) =>
            {
                var w = (Window)s;
                // прозрачные окна сами рисуют свои края и тень
                if (w is Sheet || w is MenuWindow || w is NotificationPanel || w.AllowsTransparency || all.TryGetValue(w, out _) || new WindowInteropHelper(w).Handle == IntPtr.Zero) return;
                all.Add(w, new Shadow(w));
            }));
        }

        const int Margin = 70, Corner = 4, Core = 2 * (Margin + 40) + 2;
        [StructLayout(LayoutKind.Sequential)] struct RECT { public int Left, Top, Right, Bottom; }
        [DllImport("dwmapi.dll")] static extern int DwmGetWindowAttribute(IntPtr h, int attr, out RECT value, int size);
        [DllImport("dwmapi.dll")] static extern int DwmSetWindowAttribute(IntPtr h, int attr, ref int value, int size);
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int height, uint flags);
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr h, int index);
        [DllImport("user32.dll")] static extern int SetWindowLong(IntPtr h, int index, int value);
        [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsIconic(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsZoomed(IntPtr h);
        [DllImport("user32.dll")] static extern uint GetDpiForWindow(IntPtr h);

        [DllImport("user32.dll")] static extern int GetWindowRgnBox(IntPtr h, out RECT box);
        [DllImport("dwmapi.dll", EntryPoint = "DwmGetWindowAttribute")] static extern int DwmGetWindowInt(IntPtr h, int attr, out int value, int size);

        // MyDockFinder прячет окно на время своей анимации (сворачивание «джинном», открытие, закрытие)
        // и Windows об этом не сообщает, поэтому состояние окна проверяется само, каждый кадр
        const int SettleMs = 470, OpenMs = 450, FadeMs = 240;
        bool faded = true;   // тень спрятана: в следующий раз она проявляется, а не выскакивает
        System.Windows.Threading.DispatcherTimer watch;
        string state = "";
        bool wasHidden, wasCloaked;
        DateTime showAt;

        static BitmapSource strong, weak;
        readonly Window owner;
        readonly IntPtr main;
        Window window;
        IntPtr handle;
        readonly Grid picture = new Grid();
        bool active;

        public Shadow(Window owner)
        {
            this.owner = owner;
            main = new WindowInteropHelper(owner).Handle;
            Border(false);
            HwndSource.FromHwnd(main).AddHook((IntPtr h, int msg, IntPtr w, IntPtr l, ref bool handled) =>
            {
                // сворачивают снова, пока окно ещё считается «возвращающимся» из Dock, — тень не должна остаться
                if (msg == 0x0112 && (w.ToInt64() & 0xFFF0) == 0xF020) cameBack = false;
                if (msg == 0x0046) Lead(l);   // WM_WINDOWPOSCHANGING: тень едет вместе с окном, а не следом
                if (msg == 0x0047) Place();   // WM_WINDOWPOSCHANGED: переместили, изменили размер или порядок окон
                return IntPtr.Zero;
            });
            owner.Activated += (s, e) => { active = true; Paint(); Place(); };
            owner.Deactivated += (s, e) => { active = false; Paint(); Place(); };
            owner.Closed += (s, e) => { watch?.Stop(); CloseGrips(); window?.Close(); window = null; handle = IntPtr.Zero; };
            owner.ContentRendered += (s, e) => { active = owner.IsActive; Create(); };
            // если окно уже нарисовано к этому моменту, событие не придёт
            owner.Dispatcher.BeginInvoke(System.Windows.Threading.DispatcherPriority.Background, new Action(() => { if (new WindowInteropHelper(owner).Handle != IntPtr.Zero && owner.IsVisible) { active = owner.IsActive; Create(); } }));
        }

        internal IntPtr Handle => handle;

        // по скруглению Windows 11 обводит окно своей серой линией — на углах поверх тени она заметна
        void Border(bool system)
        {
            int color = unchecked((int)(system ? 0xFFFFFFFF : 0xFFFFFFFE));
            DwmSetWindowAttribute(main, 34, ref color, 4);
        }

        /// <summary>Тень под окном чужой программы: следит за ним не сама, а по вызовам фонового процесса.</summary>
        internal Shadow(IntPtr other, bool isNew)
        {
            main = other;
            Border(false);
            active = GetForegroundWindow() == other;
            Create();
            // окно, открытое только что, ещё «вылетает» из Dock
            if (!isNew) { showAt = DateTime.MinValue; state = ""; Check(); Place(); }
        }

        [DllImport("user32.dll")] static extern IntPtr GetForegroundWindow();
        [DllImport("user32.dll")] static extern IntPtr GetWindow(IntPtr h, uint cmd);
        RECT last;

        /// <summary>Шаг слежения за чужим окном: активность, положение, порядок окон.</summary>
        internal void Follow()
        {
            var now = GetForegroundWindow() == main;
            if (now != active) { active = now; Paint(); Place(); }
            var before = state;
            Check();
            if (state != "" || before != state) return;
            if (DwmGetWindowAttribute(main, 9, out var r, Marshal.SizeOf(typeof(RECT))) != 0) return;
            if (r.Left != last.Left || r.Top != last.Top || r.Right != last.Right || r.Bottom != last.Bottom || IsZoomed(main) != zoomed || GetWindow(main, 2) != handle) Place();
        }
        bool zoomed;

        internal void Remove()
        {
            Border(true);
            window?.Close();
            window = null;
            handle = IntPtr.Zero;
        }

        void Create()
        {
            if (window != null) return;
            window = new Sheet
            {
                WindowStyle = WindowStyle.None, AllowsTransparency = true, Background = Brushes.Transparent, ResizeMode = ResizeMode.NoResize,
                ShowInTaskbar = false, ShowActivated = false, Focusable = false, Width = 10, Height = 10, Left = -20000, Top = -20000, Content = picture, Title = ""
            };
            var h = new WindowInteropHelper(window).EnsureHandle();
            // сквозной для мыши, не берёт фокус, не виден в Alt+Tab
            SetWindowLong(h, -20, GetWindowLong(h, -20) | 0x00000020 | 0x08000000 | 0x00000080);
            // Windows 11 не должна ни скруглять это окно, ни обводить его рамкой
            int square = 1, noBorder = unchecked((int)0xFFFFFFFE);
            DwmSetWindowAttribute(h, 33, ref square, 4);
            DwmSetWindowAttribute(h, 34, ref noBorder, 4);
            window.Show();
            handle = h;
            showAt = DateTime.UtcNow.AddMilliseconds(OpenMs);
            Paint();
            Check();
            if (owner == null) return;
            watch = new System.Windows.Threading.DispatcherTimer(System.Windows.Threading.DispatcherPriority.Render) { Interval = TimeSpan.FromMilliseconds(15) };
            watch.Tick += (s, e) => Check();
            watch.Start();
        }

        /// <summary>Почему окна сейчас не видно на экране; пусто — видно.</summary>
        /// <summary>Пока окно само несёт на себе нарисованную тень (сворачивание), отдельная тень убрана.</summary>
        internal void Hold(bool on)
        {
            held = on;
            if (!on) { wasHidden = false; showAt = DateTime.MinValue; faded = false; picture.Opacity = 1; }
            Check();
        }
        bool held;
        DateTime forced;   // до этого времени тень не прячется, что бы ни происходило с окном

        /// <summary>Окно возвращается к обычному виду: тень сразу и в полную силу встаёт вокруг указанного прямоугольника.</summary>
        internal void Take(int left, int top, int right, int bottom)
        {
            held = false; wasHidden = false; showAt = DateTime.MinValue; state = ""; faded = false;
            forced = DateTime.UtcNow.AddMilliseconds(1200);
            if (handle == IntPtr.Zero) return;
            picture.BeginAnimation(UIElement.OpacityProperty, null);
            picture.Opacity = 1;
            var m = (int)Math.Round(Margin * GetDpiForWindow(main) / 96.0);
            SetWindowPos(handle, main, left - m, top - m, right - left + 2 * m, bottom - top + 2 * m, 0x0010 | 0x0040);
        }

        /// <summary>Тень активного окна — ею же окно обводит свой снимок.</summary>
        internal static Grid Painted()
        {
            if (strong == null) { strong = Render(46, 18, 0.50, 10, 3, 0.30); weak = Render(22, 8, 0.30, 6, 1, 0.20); }
            var grid = new Grid();
            Slice(grid, strong);
            return grid;
        }

        internal const int Room = Margin;

        /// <summary>Для проверки: самая плотная точка тени на изгибе угла и тень рядом, снаружи от него.</summary>
        internal static (int bend, int beside) CornerAlpha()
        {
            Painted();
            var pixels = new byte[10 * 10 * 4];
            strong.CopyPixels(new Int32Rect(Margin - 2, Margin - 2, 10, 10), pixels, 40, 0);
            int Alpha(int x, int y) => pixels[y * 40 + x * 4 + 3];
            int bend = 0;
            for (int i = 2; i < 6; i++)
                for (int j = 2; j < 6; j++)
                    bend = Math.Max(bend, Alpha(i, j));
            return (bend, Alpha(0, 0));
        }

        const int LingerMs = 50, LandedMs = 440;   // анимация Dock из свёрнутого длится 480–510 мс
        DateTime cloakedSince;
        bool cameBack;       // окно возвращается из свёрнутого

        string Concealed()
        {
            if (held) return "held";
            if (IsIconic(main)) { cameBack = true; cloakedSince = default(DateTime); return "iconic"; }
            if (DateTime.UtcNow < forced) return "";
            if (!IsWindowVisible(main)) return "invisible";
            if (DwmGetWindowInt(main, 14, out var cloaked, 4) == 0 && cloaked != 0)
            {
                if (cloakedSince == default(DateTime)) cloakedSince = DateTime.UtcNow;
                var gone = (DateTime.UtcNow - cloakedSince).TotalMilliseconds;
                // Dock прячет окно чуть раньше, чем показывает свой летящий снимок: без запаса тень мигает
                if (!cameBack && state == "" && gone < LingerMs) return "";
                // а из Dock снимок долетает с бледной тенью: настоящая встаёт под ним за миг до конца
                // только своим окнам: у чужих анимация дольше, и пустая тень вставала раньше самого окна
                if (owner != null && cameBack && gone > LandedMs && gone < LandedMs + 250) return "";
                return "cloaked " + cloaked;
            }
            cloakedSince = default(DateTime);
            if (GetWindowRgnBox(main, out _) == 1) return "empty region";
            return "";
        }

        void Check()
        {
            if (handle == IntPtr.Zero) return;
            var now = Concealed();
            if (owner != null && now == "" && gripsShown && !IsWindowEnabled(main)) Place();
            if (owner != null && now == "" && !gripsShown && Resizable && state == "" && IsWindowEnabled(main) && !IsZoomed(main)) Place();
            // после Dock окно ещё «летит» на место
            if (now != "")
            {
                wasHidden = true;
                // MyDockFinder на время анимации из Dock «прячет» окно и открывает его, когда оно долетело
                if (now.StartsWith("cloaked")) wasCloaked = true; else if (now == "iconic") wasCloaked = false;
            }
            else if (wasHidden)
            {
                wasHidden = false;
                if (wasCloaked) { wasCloaked = false; showAt = DateTime.MinValue; faded = false; picture.BeginAnimation(UIElement.OpacityProperty, null); picture.Opacity = 1; }
                else showAt = DateTime.UtcNow.AddMilliseconds(SettleMs);
            }
            if (now == "" && DateTime.UtcNow < showAt) now = "settling";
            if (now == "" && cloakedSince == default(DateTime)) cameBack = false;
            if (now == state) return;
            state = now;
            Note(now);
            Place();
        }

        // что происходило с окном — если тень снова где-то отстанет
        internal static void Note(string what)
        {
            try
            {
                var dir = System.IO.Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), typeof(Shadow).Namespace);
                System.IO.Directory.CreateDirectory(dir);
                var file = System.IO.Path.Combine(dir, "shadow.log");
                if (System.IO.File.Exists(file) && new System.IO.FileInfo(file).Length > 100000) System.IO.File.Delete(file);
                System.IO.File.AppendAllText(file, DateTime.Now.ToString("HH:mm:ss.fff ") + (what == "" ? "shown" : what) + Environment.NewLine);
            }
            catch (System.IO.IOException) { }
            catch (UnauthorizedAccessException) { }
        }

        void Paint()
        {
            if (strong == null) { strong = Render(46, 18, 0.50, 10, 3, 0.30); weak = Render(22, 8, 0.30, 6, 1, 0.20); }
            Slice(picture, active ? strong : weak);
        }

        static void Slice(Grid picture, BitmapSource source)
        {
            picture.Children.Clear();
            picture.ColumnDefinitions.Clear();
            picture.RowDefinitions.Clear();
            // девять частей: углы как есть, стороны тянутся, середина пустая (под окном тени нет — оно бывает прозрачным)
            int edge = Margin + 40;
            foreach (var size in new[] { new GridLength(edge), new GridLength(1, GridUnitType.Star), new GridLength(edge) })
            {
                picture.ColumnDefinitions.Add(new ColumnDefinition { Width = size });
                picture.RowDefinitions.Add(new RowDefinition { Height = size });
            }
            int[] at = { 0, edge, Core - edge }, len = { edge, Core - 2 * edge, edge };
            for (int y = 0; y < 3; y++)
                for (int x = 0; x < 3; x++)
                {
                    if (x == 1 && y == 1) continue;
                    var part = new Image { Source = new CroppedBitmap(source, new Int32Rect(at[x], at[y], len[x], len[y])), Stretch = Stretch.Fill, SnapsToDevicePixels = true };
                    Grid.SetColumn(part, x); Grid.SetRow(part, y);
                    picture.Children.Add(part);
                }
        }

        // заготовка скруглена вдвое сильнее выреза: иначе на изгибе её чёрный край просвечивает двумя точками
        static BitmapSource Render(double blur, double drop, double opacity, double nearBlur, double nearDrop, double nearOpacity)
        {
            var box = new Rect(Margin, Margin, Core - 2 * Margin, Core - 2 * Margin);
            Rectangle Layer(double b, double d, double o)
            {
                var r = new Rectangle { Width = box.Width, Height = box.Height, RadiusX = 2 * Corner, RadiusY = 2 * Corner, Fill = Brushes.Black, Effect = new DropShadowEffect { BlurRadius = b, ShadowDepth = d, Direction = 270, Opacity = o } };
                Canvas.SetLeft(r, box.X); Canvas.SetTop(r, box.Y);
                return r;
            }
            var canvas = new Canvas { Width = Core, Height = Core };
            canvas.Children.Add(Layer(blur, drop, opacity));
            canvas.Children.Add(Layer(nearBlur, nearDrop, nearOpacity));
            var holder = new Grid { Width = Core, Height = Core, Children = { canvas } };
            holder.Clip = new CombinedGeometry(GeometryCombineMode.Exclude, new RectangleGeometry(new Rect(0, 0, Core, Core)), new RectangleGeometry(box, Corner, Corner));
            holder.Measure(new Size(Core, Core));
            holder.Arrange(new Rect(0, 0, Core, Core));
            var bitmap = new RenderTargetBitmap(Core, Core, 96, 96, PixelFormats.Pbgra32);
            bitmap.Render(holder);
            bitmap.Freeze();
            return bitmap;
        }

        [StructLayout(LayoutKind.Sequential)] struct WINDOWPOS { public IntPtr Window, After; public int X, Y, Width, Height; public uint Flags; }
        [DllImport("user32.dll", EntryPoint = "GetWindowRect")] static extern bool WindowRect(IntPtr h, out RECT r);

        // при перетаскивании тень переставляется ещё до самого окна: вместе они попадают в один кадр
        void Lead(IntPtr l)
        {
            if (handle == IntPtr.Zero || state != "" || IsZoomed(main)) return;
            var p = (WINDOWPOS)Marshal.PtrToStructure(l, typeof(WINDOWPOS));
            if ((p.Flags & 0x0002) != 0 || !WindowRect(main, out var now)) return;   // положение не меняется
            if ((p.Flags & 0x0001) == 0 && (p.Width != now.Right - now.Left || p.Height != now.Bottom - now.Top)) return;
            if (DwmGetWindowAttribute(main, 9, out var frame, Marshal.SizeOf(typeof(RECT))) != 0) return;
            var m = (int)Math.Round(Margin * GetDpiForWindow(main) / 96.0);
            SetWindowPos(handle, IntPtr.Zero, frame.Left + (p.X - now.Left) - m, frame.Top + (p.Y - now.Top) - m, 0, 0, 0x0001 | 0x0004 | 0x0010);
        }

        void Place()
        {
            if (handle == IntPtr.Zero) return;
            zoomed = IsZoomed(main);
            if (state != "" || Concealed() != "" || zoomed || DwmGetWindowAttribute(main, 9, out var r, Marshal.SizeOf(typeof(RECT))) != 0)
            {
                SetWindowPos(handle, IntPtr.Zero, 0, 0, 0, 0, 0x0080 | 0x0010 | 0x0004 | 0x0002 | 0x0001);   // спрятать
                // спрятанная на время анимации Dock остаётся нарисованной, чтобы вернуться без задержки
                if (!state.StartsWith("cloaked"))
                {
                    faded = true;
                    picture.BeginAnimation(UIElement.OpacityProperty, null);
                    picture.Opacity = 0;
                }
                if (owner != null) PlaceGrips(false, default(RECT));
                return;
            }
            last = r;
            if (owner != null) PlaceGrips(true, r);
            if (faded)
            {
                faded = false;
                picture.Opacity = 1;
                picture.BeginAnimation(UIElement.OpacityProperty, new System.Windows.Media.Animation.DoubleAnimation(0, 1, TimeSpan.FromMilliseconds(FadeMs))
                    { FillBehavior = System.Windows.Media.Animation.FillBehavior.Stop });
            }
            var m = (int)Math.Round(Margin * GetDpiForWindow(main) / 96.0);
            // сразу под своим окном; без активации
            SetWindowPos(handle, main, r.Left - m, r.Top - m, r.Right - r.Left + 2 * m, r.Bottom - r.Top + 2 * m, 0x0010 | 0x0040);
        }
    }
}
