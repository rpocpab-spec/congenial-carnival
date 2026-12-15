using System;
using System.Diagnostics;
using System.Globalization;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Interop;
using System.Windows.Media;
using System.Windows.Shapes;
using System.Windows.Threading;
using System.Collections.Generic;

namespace MacExplorer
{
    /// <summary>
    /// Окно Claude как на Mac: три кружка на месте кнопки ☰, кнопки Windows справа закрашены,
    /// а в верхней строке рядом с названием — «Файл Правка Вид Окно Справка».
    /// Внутри самой программы ничего не меняется: всё нарисовано окнами поверх.
    /// </summary>
    static class ClaudeChrome
    {
        [StructLayout(LayoutKind.Sequential)] struct RECT { public int Left, Top, Right, Bottom; }
        [StructLayout(LayoutKind.Sequential)] struct POINT { public int X, Y; }
        delegate bool EnumProc(IntPtr h, IntPtr p);
        [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc f, IntPtr p);
        [DllImport("user32.dll")] static extern bool IsWindow(IntPtr h);
        [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)] static extern IntPtr CreateWindowEx(int ex, string cls, string name, int style, int x, int y, int w, int height, IntPtr parent, IntPtr menu, IntPtr instance, IntPtr param);
        [DllImport("user32.dll")] static extern bool DestroyWindow(IntPtr h);
        [DllImport("user32.dll")] static extern bool ShowWindow(IntPtr h, int how);
        [DllImport("user32.dll")] static extern IntPtr GetParent(IntPtr h);
        [DllImport("user32.dll")] static extern bool ClientToScreen(IntPtr h, ref POINT p);
        [DllImport("user32.dll")] static extern bool SetLayeredWindowAttributes(IntPtr h, uint key, byte alpha, uint flags);
        [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsIconic(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsZoomed(IntPtr h);
        [DllImport("user32.dll")] static extern IntPtr GetForegroundWindow();
        [DllImport("user32.dll")] static extern bool SetForegroundWindow(IntPtr h);
        [DllImport("user32.dll")] static extern IntPtr GetWindow(IntPtr h, int cmd);
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int height, uint flags);
        [DllImport("user32.dll")] static extern bool PostMessage(IntPtr h, int msg, IntPtr w, IntPtr l);
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr h, int index);
        [DllImport("user32.dll")] static extern int SetWindowLong(IntPtr h, int index, int value);
        [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int max);
        [DllImport("user32.dll")] static extern bool GetCursorPos(out POINT p);
        [DllImport("user32.dll")] static extern bool SetCursorPos(int x, int y);
        [DllImport("user32.dll")] static extern void mouse_event(uint flags, int dx, int dy, int data, IntPtr extra);
        [DllImport("user32.dll")] static extern void keybd_event(byte key, byte scan, uint flags, IntPtr extra);
        [DllImport("user32.dll")] static extern IntPtr GetDC(IntPtr h);
        [DllImport("user32.dll")] static extern int ReleaseDC(IntPtr h, IntPtr dc);
        [DllImport("gdi32.dll")] static extern uint GetPixel(IntPtr dc, int x, int y);
        [DllImport("dwmapi.dll")] static extern int DwmGetWindowAttribute(IntPtr h, int attr, out RECT value, int size);
        [DllImport("dwmapi.dll", EntryPoint = "DwmGetWindowAttribute")] static extern int DwmGetWindowInt(IntPtr h, int attr, out int value, int size);

        // где у Claude стоят его кнопки — от левого верхнего угла видимого окна, при масштабе 100 %
        const int BarHeight = 40, MenuButton = 25, SideButton = 58, BackButton = 90, ForwardButton = 120, Middle = 21;
        // LeftWidth кончается прямо перед переключателем «чат / код», он остаётся на месте
        const int LeftWidth = 151, RightWidth = 140;

        /// <summary>Какое окно считать окном Claude (проверка подставляет своё).</summary>
        internal static Func<IntPtr, bool> Match = IsClaude;
        internal static Window Menu;
        internal static HwndSource Left, Right;
        static IntPtr menu, target;
        static int placed = -1;
        static IntPtr leftHolder, rightHolder;
        static DispatcherTimer timer;
        static int tick;
        static Canvas left;
        static Border right, back;
        static StackPanel titles;
        static readonly List<Ellipse> lights = new List<Ellipse>();
        static readonly List<UIElement> marks = new List<UIElement>();
        static readonly List<Path> icons = new List<Path>();
        static bool active = true;

        static bool IsClaude(IntPtr h)
        {
            var name = new StringBuilder(64);
            GetClassName(h, name, 64);
            if (name.ToString() != "Chrome_WidgetWin_1") return false;
            GetWindowThreadProcessId(h, out var pid);
            try { using var p = Process.GetProcessById((int)pid); return p.ProcessName.Equals("claude", StringComparison.OrdinalIgnoreCase); }
            catch (Exception) { return false; }
        }

        static bool Fits(IntPtr h)
        {
            if (!IsWindowVisible(h) || (GetWindowLong(h, -20) & (0x80 | 0x08000000)) != 0) return false;
            return Bounds(h, out var r) && r.Right - r.Left > 500 && r.Bottom - r.Top > 300 && Match(h);
        }

        static bool Bounds(IntPtr h, out RECT r) => DwmGetWindowAttribute(h, 9, out r, 16) == 0;
        [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);

        [DllImport("user32.dll", CharSet = CharSet.Unicode)] internal static extern int GetWindowText(IntPtr h, StringBuilder s, int max);

        internal static string Describe()
        {
            if (!Bounds(target, out var r) || Left == null) return "nothing";
            var origin = default(POINT);
            ClientToScreen(target, ref origin);
            GetWindowRect(leftHolder, out var a);
            return "frame " + r.Left + "," + r.Top + " client " + origin.X + "," + origin.Y + " lights " + a.Left + "," + a.Top + "-" + a.Right + "," + a.Bottom + " visible " + IsWindowVisible(leftHolder) + " style " + GetWindowLong(leftHolder, -16).ToString("X8") + " ex " + GetWindowLong(leftHolder, -20).ToString("X8");
        }

        /// <summary>Цвет на экране в середине первого кружка (RRGGBB).</summary>
        internal static uint Probe()
        {
            if (!Bounds(target, out var r)) return 0;
            var p = Pixel(r.Left + 20, r.Top + Middle);
            return ((p & 0xFF) << 16) | (p & 0xFF00) | ((p >> 16) & 0xFF);
        }

        static bool Shown(IntPtr h) => IsWindow(h) && IsWindowVisible(h) && !IsIconic(h) && !(DwmGetWindowInt(h, 14, out var cloaked, 4) == 0 && cloaked != 0);

        public static void Start()
        {
            Stop();
            timer = new DispatcherTimer(DispatcherPriority.Render) { Interval = TimeSpan.FromMilliseconds(15) };
            timer.Tick += (s, e) =>
            {
                try { Follow(); }
                catch (Exception) { }
            };
            timer.Start();
        }

        public static void Stop()
        {
            timer?.Stop();
            Drop();
            if (hmenu != IntPtr.Zero && attachedTo != IntPtr.Zero && IsWindow(attachedTo) && GetMenu(attachedTo) == hmenu) { SetMenu(attachedTo, IntPtr.Zero); DrawMenuBar(attachedTo); }
            attachedTo = IntPtr.Zero;
            Menu?.Close();
            Menu = null;
            menu = target = IntPtr.Zero;
        }

        static void Follow()
        {
            var front = GetForegroundWindow();
            if (front != target && Fits(front)) target = front;
            if (tick++ % 40 == 0 && (target == IntPtr.Zero || !IsWindow(target)))
                EnumWindows((h, p) => { if (!Fits(h)) return true; target = h; return false; }, IntPtr.Zero);

            RECT r = default(RECT);
            if (target == IntPtr.Zero || !Shown(target) || !Bounds(target, out r))
            {
                Menu?.Hide();
                return;
            }
            // окно Claude сменилось или закрылось вместе с нашими кнопками — строим заново
            if (Left == null || Left.IsDisposed || !IsWindow(leftHolder) || GetParent(leftHolder) != target) Build();
            Lights(front == target || MenuWindow.IsOpen);
            // кнопки — часть самого окна, поэтому едут вместе с ним; двигать надо только при смене ширины
            var origin = default(POINT);
            ClientToScreen(target, ref origin);
            int width = r.Right - r.Left, x = r.Left - origin.X, y = r.Top - origin.Y;
            int key = width * 7919 + x * 31 + y;
            if (key != placed || tick % 30 == 0)
            {
                placed = key;
                SetWindowPos(leftHolder, IntPtr.Zero, x + 1, y + 1, LeftWidth, BarHeight - 2, 0x0050);
                SetWindowPos(rightHolder, IntPtr.Zero, x + width - RightWidth - 1, y + 1, RightWidth, BarHeight - 2, 0x0050);
            }
            if (front == target && tick % 20 == 1) Colour(r);

            // меню — настоящее меню окна: его берёт верхняя строка MyDockFinder
            var before = attachedTo;
            Attach();
            if (attachedTo != before && front == target) Nudge();
            Poll(front == target);
            if (Menu == null) return;
            if (front == target || MenuWindow.IsOpen)
            {
                if (!Menu.IsVisible) Menu.Show();
                if (tick % 20 == 1)
                {
                    SetWindowPos(menu, (IntPtr)(-1), 0, 0, 0, 0, 0x0013);
                    Ink();
                }
                if (tick % 40 == 1) Align();
            }
            else Menu.Hide();
        }

        [DllImport("oleacc.dll")] static extern int AccessibleObjectFromWindow(IntPtr h, uint id, ref Guid riid, [MarshalAs(UnmanagedType.IUnknown)] out object obj);

        /// <summary>Что видит MSAA в меню окна: так, судя по всему, MyDockFinder берёт пункты.</summary>
        static async void Probe(IntPtr win)
        {
            await Task.Delay(1500);
            try
            {
                var iid = new Guid("618736E0-3C3D-11CF-810C-00AA00389B71");
                foreach (var id in new uint[] { 0xFFFFFFFD, 0xFFFFFFFC, 0xFFFFFFFC + 0 })
                {
                    int hr = AccessibleObjectFromWindow(win, id, ref iid, out var acc);
                    string info = "hr=" + hr.ToString("X");
                    if (hr == 0 && acc != null)
                    {
                        var t = acc.GetType();
                        object Get(string n, params object[] a) { try { return t.InvokeMember(n, System.Reflection.BindingFlags.GetProperty, null, acc, a); } catch (Exception e) { return "err:" + e.GetType().Name; } }
                        info += " children=" + Get("accChildCount") + " role=" + Get("accRole", 0) + " name=" + Get("accName", 0);
                        for (int i = 1; i <= 3; i++) info += " [" + i + ":" + Get("accName", i) + "]";
                    }
                    Log("msaa id=" + id.ToString("X") + " " + info);
                }
                var cls = new StringBuilder(64);
                GetClassName(win, cls, 64);
                Log("class=" + cls + " style=" + GetWindowLong(win, -16).ToString("X8") + " ex=" + GetWindowLong(win, -20).ToString("X8") + " hasMenu=" + (GetMenu(win) != IntPtr.Zero));
            }
            catch (Exception e) { Log("probe failed " + e.Message); }
        }

        /// <summary>Встаём сразу за словом «Claude», которое рисует MyDockFinder: ищем его на экране.</summary>
        static void Align()
        {
            var dc = GetDC(IntPtr.Zero);
            try
            {
                int start = -1, last = -1;
                for (int x = 66; x < 420; x++)
                {
                    bool ink = false;
                    for (int y = 7; y <= 19 && !ink; y += 3)
                    {
                        uint a = GetPixel(dc, x, y), b = GetPixel(dc, x, 1);
                        if (a == 0xFFFFFFFF || b == 0xFFFFFFFF) continue;
                        int d = Math.Abs((int)(a & 0xFF) - (int)(b & 0xFF)) + Math.Abs((int)((a >> 8) & 0xFF) - (int)((b >> 8) & 0xFF)) + Math.Abs((int)((a >> 16) & 0xFF) - (int)((b >> 16) & 0xFF));
                        ink = d > 150;
                    }
                    if (ink) { if (start < 0 && x > 70) start = x; if (start >= 0) last = x; }
                    else if (start >= 0 && x - last >= 9) break;
                }
                if (start > 0 && last > start) Menu.Left = last + 3;
            }
            finally { ReleaseDC(IntPtr.Zero, dc); }
        }

        // ---- настоящее меню окна Claude ----
        static IntPtr hmenu, attachedTo;
        static readonly Dictionary<uint, Action> actions = new Dictionary<uint, Action>();
        static uint lastHot;
        static bool wasDown;
        static string logPath;

        [DllImport("user32.dll")] static extern IntPtr CreateMenu();
        [DllImport("user32.dll")] static extern IntPtr CreatePopupMenu();
        [DllImport("user32.dll")] static extern bool SetMenu(IntPtr h, IntPtr m);
        [DllImport("user32.dll")] static extern IntPtr GetMenu(IntPtr h);
        [DllImport("user32.dll")] static extern bool DestroyMenu(IntPtr m);
        [DllImport("user32.dll")] static extern bool DrawMenuBar(IntPtr h);
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern bool AppendMenu(IntPtr m, uint flags, UIntPtr id, string text);
        [DllImport("user32.dll")] static extern uint GetMenuState(IntPtr m, uint id, uint flags);
        [DllImport("user32.dll")] static extern short GetAsyncKeyState(int key);

        [DllImport("user32.dll")] static extern IntPtr GetShellWindow();

        /// <summary>MyDockFinder берёт меню в момент смены окна: «уходим» на рабочий стол и сразу возвращаемся.</summary>
        static async void Nudge()
        {
            var win = target;
            await Task.Delay(300);
            SetForegroundWindow(GetShellWindow());
            await Task.Delay(120);
            SetForegroundWindow(win);
            Log("nudged");
        }

        static void Log(string text)
        {
            try
            {
                logPath ??= System.IO.Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile), "Downloads", "MacExplorer", "claude-menu.log");
                System.IO.Directory.CreateDirectory(System.IO.Path.GetDirectoryName(logPath));
                System.IO.File.AppendAllText(logPath, DateTime.Now.ToString("HH:mm:ss.fff ") + text + "\n");
            }
            catch (Exception) { }
        }

        static void Attach()
        {
            if (attachedTo == target && GetMenu(target) == hmenu && hmenu != IntPtr.Zero) return;
            if (hmenu != IntPtr.Zero && attachedTo != IntPtr.Zero && IsWindow(attachedTo) && GetMenu(attachedTo) == hmenu) SetMenu(attachedTo, IntPtr.Zero);
            actions.Clear();
            hmenu = CreateMenu();
            uint id = 100;
            foreach (var (title, items) in Menus())
            {
                var pop = CreatePopupMenu();
                foreach (var item in items())
                {
                    if (item == null) { AppendMenu(pop, 0x800, UIntPtr.Zero, null); continue; }
                    actions[id] = item.Run;
                    AppendMenu(pop, 0, (UIntPtr)id, item.Text);
                    id++;
                }
                AppendMenu(hmenu, 0x10, (UIntPtr)(ulong)(long)pop, title);
            }
            attachedTo = target;
            var ok = SetMenu(target, hmenu);
            DrawMenuBar(target);
            Log("menu attached to " + target + " ok=" + ok + " items=" + actions.Count);
            if (Bounds(target, out var r)) { var o = default(POINT); ClientToScreen(target, ref o); Log("client top offset " + (o.Y - r.Top)); }
        }

        /// <summary>Пока открыто наше меню, смотрим, какой пункт подсвечен; отпустили кнопку — выполняем.</summary>
        static void Poll(bool frontNow)
        {
            if (!frontNow || hmenu == IntPtr.Zero) { lastHot = 0; return; }
            uint hot = 0;
            foreach (var key in actions.Keys)
                if ((GetMenuState(hmenu, key, 0) & 0x80) != 0) { hot = key; break; }
            if (hot != 0 && hot != lastHot) Log("highlighted " + hot);
            bool down = (GetAsyncKeyState(0x01) & 0x8000) != 0;
            if (hot == 0 && lastHot != 0 && actions.TryGetValue(lastHot, out var run))
            {
                Log("run " + lastHot);
                lastHot = 0;
                run();
                return;
            }
            lastHot = hot != 0 ? hot : (down ? lastHot : 0);
            wasDown = down;
        }

        static uint Pixel(int x, int y)
        {
            var dc = GetDC(IntPtr.Zero);
            var p = GetPixel(dc, x, y);
            ReleaseDC(IntPtr.Zero, dc);
            return p;
        }

        static void Colour(RECT r)
        {
            var p = Pixel(r.Right - RightWidth - 8, r.Top + 6);
            if (p == 0xFFFFFFFF) return;
            var fill = new SolidColorBrush(Color.FromRgb((byte)p, (byte)(p >> 8), (byte)(p >> 16)));
            right.Background = fill;
            back.Background = fill;
            bool dark = 0.3 * (byte)p + 0.6 * (byte)(p >> 8) + 0.1 * (byte)(p >> 16) < 128;
            foreach (var icon in icons) icon.Stroke = new SolidColorBrush(dark ? Color.FromRgb(0xC8, 0xC8, 0xC8) : Color.FromRgb(0x55, 0x55, 0x55));
        }

        /// <summary>Белые буквы на тёмной строке меню, чёрные на светлой — как у самого MyDockFinder.</summary>
        static void Ink()
        {
            var p = Pixel((int)Menu.Left - 6, 4);
            if (p == 0xFFFFFFFF) return;
            bool dark = 0.3 * (byte)p + 0.6 * (byte)(p >> 8) + 0.1 * (byte)(p >> 16) < 140;
            foreach (Border b in titles.Children) ((TextBlock)b.Child).Foreground = dark ? Brushes.White : Brushes.Black;
        }

        static readonly uint[] Colours = { 0xFFFF5F57, 0xFFFFBD2E, 0xFF28C940 };

        static void Lights(bool on)
        {
            if (on == active) return;
            active = on;
            for (int i = 0; i < 3; i++) Paint(i);
        }

        static void Paint(int i)
        {
            var c = active ? Colours[i] : 0xFFCDCDCD;
            lights[i].Fill = new SolidColorBrush(Color.FromRgb((byte)(c >> 16), (byte)(c >> 8), (byte)c));
        }

        static Window Layer(FrameworkElement content, out IntPtr handle)
        {
            var w = new Window
            {
                WindowStyle = WindowStyle.None, AllowsTransparency = true, Background = Brushes.Transparent, ResizeMode = ResizeMode.NoResize,
                ShowInTaskbar = false, ShowActivated = false, WindowStartupLocation = WindowStartupLocation.Manual, Left = -20000, Top = -20000, Content = content,
            };
            var h = new WindowInteropHelper(w).EnsureHandle();
            SetWindowLong(h, -20, GetWindowLong(h, -20) | 0x08000000 | 0x00000080);   // не берёт фокус, не в Alt+Tab
            handle = h;
            return w;
        }

        /// <summary>Кусочек внутри окна Claude: дочернее окно со своей поверхностью поверх его картинки.</summary>
        static HwndSource Child(FrameworkElement content, int width, out IntPtr holder)
        {
            // Своё простое окно со своей поверхностью: без неё картинка Chrome закрывает нас.
            // WPF внутри него, потому что у своих окон он этот признак снимает.
            holder = CreateWindowEx(0x00080000 | 0x00000004, "Static", "MacExplorerChrome", 0x40000000 | 0x10000000 | 0x04000000 | 0x02000000,
                -width, 0, width, BarHeight - 2, target, IntPtr.Zero, IntPtr.Zero, IntPtr.Zero);
            if (holder == IntPtr.Zero) throw new System.ComponentModel.Win32Exception();
            SetLayeredWindowAttributes(holder, 0, 255, 2);
            var source = new HwndSource(new HwndSourceParameters("MacExplorerChromeContent")
            {
                ParentWindow = holder, Width = width, Height = BarHeight - 2, PositionX = 0, PositionY = 0,
                WindowStyle = 0x40000000 | 0x10000000,
            });
            source.CompositionTarget.RenderMode = RenderMode.SoftwareOnly;
            source.RootVisual = content;
            return source;
        }

        /// <summary>Убирает оба кусочка из окна Claude.</summary>
        static void Drop()
        {
            Left?.Dispose();
            Right?.Dispose();
            Left = Right = null;
            if (leftHolder != IntPtr.Zero) DestroyWindow(leftHolder);
            if (rightHolder != IntPtr.Zero) DestroyWindow(rightHolder);
            leftHolder = rightHolder = IntPtr.Zero;
        }

        static Path Icon(string data)
        {
            var path = new Path { Data = Geometry.Parse(data), StrokeThickness = 1.4, Stroke = new SolidColorBrush(Color.FromRgb(0x55, 0x55, 0x55)), StrokeStartLineCap = PenLineCap.Round, StrokeEndLineCap = PenLineCap.Round, StrokeLineJoin = PenLineJoin.Round };
            icons.Add(path);
            return path;
        }

        static void Build()
        {
            Drop();
            Menu?.Close();
            lights.Clear();
            marks.Clear();
            icons.Clear();
            active = true;
            placed = -1;
            left = new Canvas { Width = LeftWidth, Height = BarHeight - 2 };
            back = new Border { Width = LeftWidth, Height = BarHeight - 2, Background = Brushes.White };
            left.Children.Add(back);
            void Put(UIElement what, double x, double y) { Canvas.SetLeft(what, x); Canvas.SetTop(what, y); left.Children.Add(what); }
            const int middle = Middle - 1;   // содержимое начинается на точку ниже края окна
            var glyphs = new[] { "M3.5,3.5 L8.5,8.5 M8.5,3.5 L3.5,8.5", "M2.5,6 L9.5,6", "M6,2.5 L6,9.5 M2.5,6 L9.5,6" };
            var group = new Canvas { Width = 52, Height = 14, Background = Brushes.Transparent };
            for (int i = 0; i < 3; i++)
            {
                int n = i;
                var circle = new Ellipse { Width = 12, Height = 12, Stroke = new SolidColorBrush(Color.FromArgb(0x26, 0, 0, 0)), StrokeThickness = 0.5 };
                lights.Add(circle);
                Paint(i);
                var mark = new Path { Data = Geometry.Parse(glyphs[i]), Stroke = new SolidColorBrush(Color.FromArgb(0x99, 0, 0, 0)), StrokeThickness = 1.2, Visibility = Visibility.Hidden, IsHitTestVisible = false };
                marks.Add(mark);
                Canvas.SetLeft(circle, i * 20); Canvas.SetTop(circle, 1);
                Canvas.SetLeft(mark, i * 20); Canvas.SetTop(mark, 1);
                circle.MouseLeftButtonUp += (s, e) => Command(n == 0 ? 0xF060 : n == 1 ? 0xF020 : IsZoomed(target) ? 0xF120 : 0xF030);
                group.Children.Add(circle);
                group.Children.Add(mark);
            }
            group.MouseEnter += (s, e) => { foreach (var m in marks) m.Visibility = Visibility.Visible; };
            group.MouseLeave += (s, e) => { foreach (var m in marks) m.Visibility = Visibility.Hidden; };
            // как на Mac: кружки с центрами 20, 40, 60, дальше боковое меню, назад и вперёд
            Put(group, 20 - 6 - 1, middle - 7);
            void Button(string data, int centre, int real)
            {
                var icon = Icon(data);
                icon.HorizontalAlignment = HorizontalAlignment.Center;
                icon.VerticalAlignment = VerticalAlignment.Center;
                var button = new Border { Width = 26, Height = 26, Background = Brushes.Transparent, Child = icon };
                button.MouseLeftButtonUp += (s, e) => Press(real);
                Put(button, centre - 13 - 1, middle - 13);
            }
            Button("M2,0.5 L14,0.5 Q15.5,0.5 15.5,2 L15.5,11 Q15.5,12.5 14,12.5 L2,12.5 Q0.5,12.5 0.5,11 L0.5,2 Q0.5,0.5 2,0.5 Z M5.5,0.5 L5.5,12.5", 84, SideButton);
            Button("M13,6 L1,6 M6,1 L1,6 L6,11", 114, BackButton);
            Button("M0,6 L12,6 M7,1 L12,6 L7,11", 142, ForwardButton);
            Left = Child(left, LeftWidth, out leftHolder);
            right = new Border { Width = RightWidth, Height = BarHeight - 2, Background = Brushes.White };
            Right = Child(right, RightWidth, out rightHolder);

            titles = new StackPanel { Orientation = Orientation.Horizontal };
            foreach (var (title, items) in Menus())
            {
                var label = new TextBlock { Text = title, FontFamily = Assets.Font, FontSize = 13, VerticalAlignment = VerticalAlignment.Center };
                TextOptions.SetTextHintingMode(label, TextHintingMode.Animated);
                var cell = new Border { Padding = new Thickness(15, 0, 15, 0), Background = new SolidColorBrush(Color.FromArgb(1, 0, 0, 0)), Child = label };
                cell.MouseLeftButtonDown += (s, e) =>
                {
                    var at = cell.PointToScreen(new Point(0, cell.ActualHeight));
                    MenuWindow.Open(items(), (int)at.X, (int)at.Y);
                };
                titles.Children.Add(cell);
            }
            Menu = Layer(titles, out menu);
            Menu.Topmost = true;
            Menu.SizeToContent = SizeToContent.Width;
            Menu.Height = WorkTop();
            // сразу после жирного «Claude», который рисует MyDockFinder
            var name = new FormattedText("Claude", CultureInfo.InvariantCulture, FlowDirection.LeftToRight, new Typeface(Assets.Font, FontStyles.Normal, FontWeights.Bold, FontStretches.Normal), 13, Brushes.Black, 1.0);
            Menu.Left = Math.Round(72 + name.Width + 16);
            Menu.Top = 0;
        }

        static double WorkTop()
        {
            var top = SystemParameters.WorkArea.Top;
            return top > 0 && top <= 80 ? top : 30;
        }

        static void Command(int command) => PostMessage(target, 0x0112, (IntPtr)command, IntPtr.Zero);

        /// <summary>Настоящий щелчок по кнопке Claude, спрятанной под нашими.</summary>
        static async void Press(int x)
        {
            if (!Bounds(target, out var r) || Left == null) return;
            GetCursorPos(out var was);
            SetForegroundWindow(target);
            timer.Stop();
            ShowWindow(leftHolder, 0);
            await Task.Delay(40);
            SetCursorPos(r.Left + x, r.Top + Middle);
            mouse_event(2, 0, 0, 0, IntPtr.Zero);
            mouse_event(4, 0, 0, 0, IntPtr.Zero);
            await Task.Delay(70);
            SetCursorPos(was.X, was.Y);
            ShowWindow(leftHolder, 8);
            timer.Start();
        }

        static void Keys(byte key, params byte[] with)
        {
            SetForegroundWindow(target);
            foreach (var m in with) keybd_event(m, 0, 0, IntPtr.Zero);
            keybd_event(key, 0, 0, IntPtr.Zero);
            keybd_event(key, 0, 2, IntPtr.Zero);
            foreach (var m in with.Reverse()) keybd_event(m, 0, 2, IntPtr.Zero);
        }

        const byte Ctrl = 0x11, Alt = 0x12;

        static IEnumerable<(string, Func<List<MacItem>>)> Menus()
        {
            yield return ("Файл", () => new List<MacItem>
            {
                new MacItem("Новый чат", () => Keys((byte)'N', Ctrl)),
                new MacItem("Настройки…", () => Keys(0xBC, Ctrl)),
                null,
                new MacItem("Закрыть окно", () => Command(0xF060)),
            });
            yield return ("Правка", () => new List<MacItem>
            {
                new MacItem("Отменить", () => Keys((byte)'Z', Ctrl)),
                new MacItem("Повторить", () => Keys((byte)'Y', Ctrl)),
                null,
                new MacItem("Вырезать", () => Keys((byte)'X', Ctrl)),
                new MacItem("Скопировать", () => Keys((byte)'C', Ctrl)),
                new MacItem("Вставить", () => Keys((byte)'V', Ctrl)),
                new MacItem("Выбрать все", () => Keys((byte)'A', Ctrl)),
                null,
                new MacItem("Найти…", () => Keys((byte)'F', Ctrl)),
            });
            yield return ("Вид", () => new List<MacItem>
            {
                new MacItem("Боковое меню", () => Press(SideButton)),
                new MacItem("Назад", () => Press(BackButton)),
                new MacItem("Вперёд", () => Press(ForwardButton)),
                null,
                new MacItem("Перезагрузить", () => Keys((byte)'R', Ctrl)),
                new MacItem("Фактический размер", () => Keys((byte)'0', Ctrl)),
                new MacItem("Увеличить", () => Keys(0xBB, Ctrl)),
                new MacItem("Уменьшить", () => Keys(0xBD, Ctrl)),
            });
            yield return ("Окно", () => new List<MacItem>
            {
                new MacItem("Свернуть", () => Command(0xF020)),
                new MacItem("Изменить масштаб", () => Command(IsZoomed(target) ? 0xF120 : 0xF030)),
            });
            yield return ("Справка", () => new List<MacItem>
            {
                new MacItem("Справка Claude", () => Process.Start(new ProcessStartInfo("https://support.claude.com") { UseShellExecute = true })),
                new MacItem("Все команды программы", () => Press(MenuButton)),
            });
        }
    }
}
