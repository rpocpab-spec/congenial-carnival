using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Interop;
using System.Windows.Media;
using System.Windows.Shapes;
using System.Windows.Threading;

namespace MacExplorer
{
    /// <summary>
    /// Обычным окнам с заголовком Windows — заголовок Catalina: кружки слева, название по центру.
    /// Полоса лежит поверх настоящего заголовка отдельным окном; в чужой программе ничего не меняется.
    /// Тащат за полосу — оба окна двигаются одним действием, поэтому она не отстаёт.
    /// </summary>
    static class TitleBars
    {
        [StructLayout(LayoutKind.Sequential)] struct RECT { public int Left, Top, Right, Bottom; }
        [StructLayout(LayoutKind.Sequential)] struct POINT { public int X, Y; }
        delegate bool EnumProc(IntPtr h, IntPtr p);
        [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc f, IntPtr p);
        [DllImport("user32.dll")] static extern bool IsWindow(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsIconic(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsZoomed(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsHungAppWindow(IntPtr h);
        [DllImport("user32.dll")] static extern IntPtr GetForegroundWindow();
        [DllImport("user32.dll")] static extern bool SetForegroundWindow(IntPtr h);
        [DllImport("user32.dll")] static extern IntPtr GetWindow(IntPtr h, int cmd);
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int height, uint flags);
        [DllImport("user32.dll")] static extern IntPtr BeginDeferWindowPos(int n);
        [DllImport("user32.dll")] static extern IntPtr DeferWindowPos(IntPtr set, IntPtr h, IntPtr after, int x, int y, int w, int height, uint flags);
        [DllImport("user32.dll")] static extern bool EndDeferWindowPos(IntPtr set);
        [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);
        [DllImport("user32.dll")] static extern bool ClientToScreen(IntPtr h, ref POINT p);
        [DllImport("user32.dll")] static extern bool GetCursorPos(out POINT p);
        [DllImport("user32.dll")] static extern bool PostMessage(IntPtr h, int msg, IntPtr w, IntPtr l);
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr h, int index);
        [DllImport("user32.dll")] static extern int SetWindowLong(IntPtr h, int index, int value);
        [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder s, int max);
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int max);
        [DllImport("dwmapi.dll")] static extern int DwmGetWindowAttribute(IntPtr h, int attr, out RECT value, int size);
        [DllImport("dwmapi.dll", EntryPoint = "DwmGetWindowAttribute")] static extern int DwmGetWindowInt(IntPtr h, int attr, out int value, int size);

        sealed class Strip
        {
            public IntPtr Target, Handle;
            public Window Window;
            public TextBlock Title;
            public Border Back;
            public readonly List<Ellipse> Lights = new List<Ellipse>();
            public readonly List<Path> Marks = new List<Path>();
            public bool Active = true, Dragging;
            public POINT Grab;
            public RECT Start;
            public int Height, Width;
            public int Style;
        }

        static readonly Dictionary<IntPtr, Strip> strips = new Dictionary<IntPtr, Strip>();
        static DispatcherTimer timer;
        static int tick;

        internal static int Count => strips.Count;
        internal static bool Has(IntPtr h) => strips.TryGetValue(h, out var s) && s.Window.IsVisible;
        /// <summary>Какие окна брать (проверка ограничивает своими).</summary>
        internal static Func<IntPtr, bool> Only;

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
            foreach (var s in strips.Values) { Restore(s); s.Window.Close(); }
            strips.Clear();
        }

        static bool Shown(IntPtr h) => IsWindow(h) && IsWindowVisible(h) && !IsIconic(h) && !(DwmGetWindowInt(h, 14, out var cloaked, 4) == 0 && cloaked != 0);

        static bool Bounds(IntPtr h, out RECT r) => DwmGetWindowAttribute(h, 9, out r, 16) == 0;

        /// <summary>Высота настоящего заголовка Windows; у программ, рисующих его сами, её нет.</summary>
        static int Caption(IntPtr h, RECT frame)
        {
            var origin = default(POINT);
            ClientToScreen(h, ref origin);
            return origin.Y - frame.Top;
        }

        static bool Wanted(IntPtr h, out RECT frame, out int caption)
        {
            frame = default(RECT);
            caption = 0;
            if (!Shown(h) || (GetWindowLong(h, -16) & 0x00C00000) != 0x00C00000) return false;
            if ((GetWindowLong(h, -20) & (0x80 | 0x08000000)) != 0) return false;
            if (Only != null && !Only(h)) return false;
            if (!Bounds(h, out frame) || frame.Right - frame.Left < 200 || frame.Bottom - frame.Top < 80) return false;
            caption = Caption(h, frame);
            if (caption < 22 || caption > 60) return false;
            GetWindowThreadProcessId(h, out var pid);
            if (Only == null && pid == Process.GetCurrentProcess().Id) return false;
            var cls = new StringBuilder(64);
            GetClassName(h, cls, 64);
            // в этих окнах «заголовок» — это их собственная верхняя панель
            if (cls.ToString() == "CabinetWClass" || cls.ToString() == "ApplicationFrameWindow") return false;
            try
            {
                using var p = Process.GetProcessById((int)pid);
                var name = p.ProcessName.Split('.')[0];
                if (Only == null && (name == "MacExplorer" || name == "MacSafari" || name == "Dock_64" || name == "Dock_32" || name == "MyDockFinder")) return false;
            }
            catch (Exception) { return false; }
            return true;
        }

        static void Follow()
        {
            if (tick++ % 12 == 0)
                EnumWindows((h, p) =>
                {
                    if (!strips.ContainsKey(h) && Wanted(h, out _, out var caption)) strips[h] = Build(h, caption);
                    return true;
                }, IntPtr.Zero);

            var front = GetForegroundWindow();
            foreach (var s in strips.Values.ToList())
            {
                if (!IsWindow(s.Target))
                {
                    s.Window.Close();
                    strips.Remove(s.Target);
                    continue;
                }
                if (!Shown(s.Target) || !Bounds(s.Target, out var r) || Caption(s.Target, r) < 22)
                {
                    s.Window.Hide();
                    continue;
                }
                if (s.Dragging) continue;
                s.Height = Caption(s.Target, r);
                s.Width = r.Right - r.Left;
                if (!s.Window.IsVisible) s.Window.Show();
                Look(s, front == s.Target || front == s.Handle);
                // прямо над своим окном: всё, что закрывает окно, закрывает и его заголовок
                var above = GetWindow(s.Target, 3);
                bool keep = above == s.Handle;
                if (above != IntPtr.Zero && (GetWindowLong(above, -20) & 8) != 0 && (GetWindowLong(s.Target, -20) & 8) == 0) above = IntPtr.Zero;
                SetWindowPos(s.Handle, keep ? IntPtr.Zero : above, r.Left + 1, r.Top, s.Width - 2, s.Height, keep ? 0x0014u : 0x0010u);
            }
        }

        static readonly uint[] Colours = { 0xFF5F57, 0xFFBD2E, 0x28C940 };
        static void Restore(Strip s)
        {
            if (s.Style == 0 || !IsWindow(s.Target)) return;
            SetWindowLong(s.Target, -16, s.Style);
            SetWindowPos(s.Target, IntPtr.Zero, 0, 0, 0, 0, 0x0037);
        }

        static Brush Solid(uint rgb) => new SolidColorBrush(Color.FromRgb((byte)(rgb >> 16), (byte)(rgb >> 8), (byte)rgb));

        static bool Enabled(IntPtr h, int n) => n == 0 || (GetWindowLong(h, -16) & (n == 1 ? 0x00020000 : 0x00010000)) != 0;

        static void Look(Strip s, bool active)
        {
            if (tick % 20 == 1)
            {
                var text = new StringBuilder(260);
                if (!IsHungAppWindow(s.Target)) GetWindowText(s.Target, text, 260);
                s.Title.Text = text.ToString();
            }
            s.Title.MaxWidth = Math.Max(0, s.Width - 160);
            if (active == s.Active) return;
            s.Active = active;
            Paint(s);
        }

        static void Paint(Strip s)
        {
            s.Back.Background = s.Active
                ? (Brush)new LinearGradientBrush(Color.FromRgb(0xEA, 0xE8, 0xEA), Color.FromRgb(0xD3, 0xD1, 0xD3), 90)
                : Solid(0xF6F6F6);
            s.Title.Foreground = Solid(s.Active ? 0x3D3D3Du : 0xAAAAAAu);
            for (int i = 0; i < 3; i++) s.Lights[i].Fill = Solid(s.Active && Enabled(s.Target, i) ? Colours[i] : 0xCDCDCD);
        }

        static Strip Build(IntPtr target, int caption)
        {
            var s = new Strip { Target = target, Height = caption };
            var grid = new Grid();
            s.Title = new TextBlock { FontFamily = Assets.Font, FontSize = 13, FontWeight = FontWeights.Medium, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center, TextTrimming = TextTrimming.CharacterEllipsis };
            TextOptions.SetTextHintingMode(s.Title, TextHintingMode.Animated);
            grid.Children.Add(s.Title);
            var group = new Canvas { Width = 52, Height = 14, Background = Brushes.Transparent, HorizontalAlignment = HorizontalAlignment.Left, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(8, 0, 0, 0) };
            var glyphs = new[] { "M3.5,3.5 L8.5,8.5 M8.5,3.5 L3.5,8.5", "M2.5,6 L9.5,6", "M6,2.5 L6,9.5 M2.5,6 L9.5,6" };
            for (int i = 0; i < 3; i++)
            {
                int n = i;
                var circle = new Ellipse { Width = 12, Height = 12, Stroke = new SolidColorBrush(Color.FromArgb(0x26, 0, 0, 0)), StrokeThickness = 0.5 };
                var mark = new Path { Data = Geometry.Parse(glyphs[i]), Stroke = new SolidColorBrush(Color.FromArgb(0x99, 0, 0, 0)), StrokeThickness = 1.2, Visibility = Visibility.Hidden, IsHitTestVisible = false };
                Canvas.SetLeft(circle, i * 20); Canvas.SetTop(circle, 1);
                Canvas.SetLeft(mark, i * 20); Canvas.SetTop(mark, 1);
                circle.MouseLeftButtonDown += (o, e) => e.Handled = true;
                circle.MouseLeftButtonUp += (o, e) =>
                {
                    if (Enabled(s.Target, n)) PostMessage(s.Target, 0x0112, (IntPtr)(n == 0 ? 0xF060 : n == 1 ? 0xF020 : IsZoomed(s.Target) ? 0xF120 : 0xF030), IntPtr.Zero);
                };
                s.Lights.Add(circle);
                s.Marks.Add(mark);
                group.Children.Add(circle);
                group.Children.Add(mark);
            }
            group.MouseEnter += (o, e) => { for (int i = 0; i < 3; i++) if (Enabled(s.Target, i)) s.Marks[i].Visibility = Visibility.Visible; };
            group.MouseLeave += (o, e) => { foreach (var m in s.Marks) m.Visibility = Visibility.Hidden; };
            grid.Children.Add(group);
            s.Back = new Border { BorderBrush = Solid(0xB4B2B4), BorderThickness = new Thickness(0, 0, 0, 1), CornerRadius = new CornerRadius(5, 5, 0, 0), Child = grid };
            s.Window = new Window
            {
                WindowStyle = WindowStyle.None, AllowsTransparency = true, Background = Brushes.Transparent, ResizeMode = ResizeMode.NoResize,
                ShowInTaskbar = false, ShowActivated = false, WindowStartupLocation = WindowStartupLocation.Manual, Left = -20000, Top = -20000, Content = s.Back,
            };
            s.Handle = new WindowInteropHelper(s.Window).EnsureHandle();
            SetWindowLong(s.Handle, -20, GetWindowLong(s.Handle, -20) | 0x08000000 | 0x00000080);
            Paint(s);
            // настоящие кнопки Windows убираем у самой программы: без системного меню их нет в заголовке вообще
            s.Style = GetWindowLong(target, -16);
            if (!IsHungAppWindow(target))
            {
                SetWindowLong(target, -16, s.Style & ~0x00080000);
                SetWindowPos(target, IntPtr.Zero, 0, 0, 0, 0, 0x0037);
            }

            s.Back.MouseLeftButtonDown += (o, e) =>
            {
                SetForegroundWindow(s.Target);
                if (e.ClickCount == 2)
                {
                    PostMessage(s.Target, 0x0112, (IntPtr)(IsZoomed(s.Target) ? 0xF120 : 0xF030), IntPtr.Zero);
                    return;
                }
                if (IsZoomed(s.Target) || IsHungAppWindow(s.Target) || !GetWindowRect(s.Target, out s.Start)) return;
                GetCursorPos(out s.Grab);
                s.Dragging = s.Back.CaptureMouse();
            };
            s.Back.MouseMove += (o, e) =>
            {
                if (s.Dragging) Drag(s);
            };
            s.Back.MouseLeftButtonUp += (o, e) =>
            {
                s.Dragging = false;
                s.Back.ReleaseMouseCapture();
            };
            s.Back.LostMouseCapture += (o, e) => s.Dragging = false;
            return s;
        }

        /// <summary>Окно и его заголовок переставляются одним действием.</summary>
        static void Drag(Strip s)
        {
            GetCursorPos(out var now);
            if (!GetWindowRect(s.Target, out var window) || !Bounds(s.Target, out var frame)) return;
            int x = s.Start.Left + now.X - s.Grab.X, y = Math.Max((int)SystemParameters.WorkArea.Top, s.Start.Top + now.Y - s.Grab.Y);
            var set = BeginDeferWindowPos(2);
            set = DeferWindowPos(set, s.Target, IntPtr.Zero, x, y, 0, 0, 0x0015);
            if (set != IntPtr.Zero) set = DeferWindowPos(set, s.Handle, IntPtr.Zero, x + frame.Left - window.Left + 1, y + frame.Top - window.Top, 0, 0, 0x0015);
            if (set != IntPtr.Zero) EndDeferWindowPos(set);
        }
    }
}
