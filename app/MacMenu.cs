using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Interop;
using System.Windows.Media;

namespace MacExplorer
{
    /// <summary>Пункт меню; null в списке — разделитель.</summary>
    sealed class MacItem
    {
        public string Text, Shortcut;
        public Action Run;
        public bool Enabled = true, Checked;
        public List<MacItem> Sub;
        public MacItem(string text, Action run = null, string shortcut = null) { Text = text; Run = run; Shortcut = shortcut; }
    }

    /// <summary>
    /// Меню как в Catalina. Материал взят из SystemAppearance.car прошивки («Mica: Menu»): цвет 0,9647 при
    /// непрозрачности 70 % поверх размытия. Фокус меню не забирает, выбранный пункт мигает, меню гаснет плавно.
    /// </summary>
    sealed class MenuWindow : Window
    {
        [StructLayout(LayoutKind.Sequential)] struct RECT { public int Left, Top, Right, Bottom; }
        [StructLayout(LayoutKind.Sequential)] struct MONITORINFO { public int Size; public RECT Monitor, Work; public int Flags; }
        [StructLayout(LayoutKind.Sequential)] struct POINT { public int X, Y; }
        [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int height, uint flags);
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr h, int index);
        [DllImport("user32.dll")] static extern int SetWindowLong(IntPtr h, int index, int value);
        [DllImport("user32.dll")] static extern IntPtr MonitorFromPoint(POINT p, int flags);
        [DllImport("user32.dll")] static extern bool GetMonitorInfo(IntPtr monitor, ref MONITORINFO info);

        static readonly List<MenuWindow> open = new List<MenuWindow>();
        public static bool IsOpen => open.Count > 0;
        // перехватчик мыши живёт в своём потоке: ему достаются только номера окон
        static volatile IntPtr[] handles = new IntPtr[0];
        static void Sync() => handles = open.Select(w => w.handle).ToArray();

        static readonly Brush Ink = Paint(0xD9000000), Faint = Paint(0x40000000), Grey = Paint(0x66000000), Blue = Paint(0xFF2F6FE0), Line = Paint(0x1C000000);
        static Brush Paint(uint argb) { var b = new SolidColorBrush(Color.FromArgb((byte)(argb >> 24), (byte)(argb >> 16), (byte)(argb >> 8), (byte)argb)); b.Freeze(); return b; }

        IntPtr handle;
        MenuWindow child;
        Border childRow;

        MenuWindow(List<MacItem> items)
        {
            WindowStyle = WindowStyle.None;
            ResizeMode = ResizeMode.NoResize;
            // слоистое окно рисуется сразу: обычное с размытием на ноутбуке оставалось пустым, пока не проведёшь мышью
            AllowsTransparency = true;
            ShowInTaskbar = false;
            ShowActivated = false;
            Topmost = true;
            SizeToContent = SizeToContent.WidthAndHeight;
            WindowStartupLocation = WindowStartupLocation.Manual;
            Left = -20000; Top = -20000;
            Background = Brushes.Transparent;
            TextOptions.SetTextRenderingMode(this, TextRenderingMode.Grayscale);
            // без подгонки букв к пикселям: иначе «О», «С» у этого шрифта подпрыгивают над строкой
            TextOptions.SetTextHintingMode(this, TextHintingMode.Animated);
            FontFamily = Assets.Font;
            FontSize = 14;
            UseLayoutRounding = true;
            var panel = new StackPanel { Margin = new Thickness(0, 4, 0, 4), MinWidth = 180 };
            foreach (var item in items) panel.Children.Add(item == null ? Separator() : Row(item));
            Content = new Border { CornerRadius = new CornerRadius(5), Child = new Border { Background = Paint(0xB3F6F6F6), BorderBrush = Paint(0x40000000), BorderThickness = new Thickness(0.5), CornerRadius = new CornerRadius(5), Child = panel } };
            SourceInitialized += (s, e) =>
            {
                handle = new WindowInteropHelper(this).Handle;
                SetWindowLong(handle, -20, GetWindowLong(handle, -20) | 0x08000000 | 0x00000080);
            };
        }

        /// <summary>Пункты меню по порядку (для проверки).</summary>
        internal UIElementCollection Rows => ((StackPanel)((Border)((Border)Content).Child).Child).Children;

        static FrameworkElement Separator() => new Border { Height = 12, Child = new Border { Height = 1, Background = Line, VerticalAlignment = VerticalAlignment.Center } };

        FrameworkElement Row(MacItem item)
        {
            var ink = item.Enabled ? Ink : Faint;
            var grid = new Grid();
            foreach (var width in new[] { new GridLength(21), new GridLength(1, GridUnitType.Star), GridLength.Auto })
                grid.ColumnDefinitions.Add(new ColumnDefinition { Width = width });
            var check = new TextBlock { Text = item.Checked ? "✓" : "", Foreground = ink, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center };
            var text = new TextBlock { Text = item.Text, Foreground = ink, VerticalAlignment = VerticalAlignment.Center };
            var tail = new TextBlock
            {
                Text = item.Sub != null ? "▶" : item.Shortcut ?? "", FontSize = item.Sub != null ? 9 : 14,
                Foreground = item.Sub != null ? ink : item.Enabled ? Grey : Faint,
                Margin = new Thickness(30, 0, item.Sub != null ? 9 : 14, 0), VerticalAlignment = VerticalAlignment.Center
            };
            Grid.SetColumn(text, 1); Grid.SetColumn(tail, 2);
            grid.Children.Add(check); grid.Children.Add(text); grid.Children.Add(tail);
            var row = new Border { Height = 19, Child = grid, Background = Brushes.Transparent };

            void Light(bool on)
            {
                row.Background = on ? Blue : Brushes.Transparent;
                check.Foreground = text.Foreground = on ? Brushes.White : ink;
                tail.Foreground = on ? Brushes.White : item.Sub != null ? ink : item.Enabled ? Grey : Faint;
            }
            row.Tag = (Action<bool>)Light;
            row.MouseEnter += (s, e) =>
            {
                CloseChild();
                if (!item.Enabled) return;
                Light(true);
                if (item.Sub == null) return;
                childRow = row;
                child = new MenuWindow(item.Sub);
                var at = row.PointToScreen(new Point(row.ActualWidth, 0));
                var from = row.PointToScreen(new Point(0, 0));
                child.Present((int)at.X, (int)(at.Y - 4 * (at.X - from.X) / row.ActualWidth), (int)from.X);
            };
            row.MouseLeave += (s, e) => { if (childRow != row) Light(false); };
            row.MouseLeftButtonUp += (s, e) => Choose(item, Light);
            row.MouseRightButtonUp += (s, e) => Choose(item, Light);
            return row;
        }

        async void Choose(MacItem item, Action<bool> light)
        {
            if (!item.Enabled || item.Sub != null || open.Count == 0) return;
            light(false);
            await Task.Delay(60);
            light(true);
            await Task.Delay(70);
            CloseAll();
            item.Run?.Invoke();
        }

        void CloseChild()
        {
            if (child == null) return;
            child.CloseChild();
            open.Remove(child);
            Sync();
            child.Close();
            child = null;
            ((Action<bool>)childRow.Tag)(false);
            childRow = null;
        }

        /// <param name="left">край, от которого меню открывается влево, если справа не помещается</param>
        void Present(int x, int y, int left)
        {
            open.Add(this);
            // размер известен до показа: окно сразу появляется на месте и нарисованным
            new WindowInteropHelper(this).EnsureHandle();
            var content = (FrameworkElement)Content;
            content.Measure(new Size(double.PositiveInfinity, double.PositiveInfinity));
            var scale = HwndSource.FromHwnd(handle).CompositionTarget.TransformToDevice.M11;
            int w = (int)Math.Ceiling(content.DesiredSize.Width * scale), h = (int)Math.Ceiling(content.DesiredSize.Height * scale);
            var info = new MONITORINFO { Size = Marshal.SizeOf(typeof(MONITORINFO)) };
            GetMonitorInfo(MonitorFromPoint(new POINT { X = x, Y = y }, 2), ref info);
            if (x + w > info.Work.Right) x = left - w;
            if (y + h > info.Work.Bottom) y = Math.Max(info.Work.Top, y - h);
            ((Border)content).Background = Vibrancy.Behind(x, y, w, h);
            Left = x / scale;
            Top = y / scale;
            Show();
            SetWindowPos(handle, (IntPtr)(-1), x, y, 0, 0, 0x0001 | 0x0010);
            Sync();
        }

        /// <summary>Показывает меню левым верхним углом в точке экрана (в пикселях).</summary>
        public static void Open(List<MacItem> items, int x, int y)
        {
            CloseAll(false);
            new MenuWindow(items).Present(x, y, x);
        }

        public static bool Contains(int x, int y)
        {
            foreach (var h in handles)
                if (GetWindowRect(h, out var r) && x >= r.Left && x < r.Right && y >= r.Top && y < r.Bottom) return true;
            return false;
        }

        public static void CloseAll(bool fade = true)
        {
            var all = open.ToArray();
            open.Clear();
            Sync();
            foreach (var w in all)
            {
                var menu = w;
                if (!fade) { menu.Close(); continue; }
                var gone = new System.Windows.Media.Animation.DoubleAnimation(0, TimeSpan.FromMilliseconds(120));   // гаснет
                gone.Completed += (s, e) => menu.Close();
                menu.BeginAnimation(OpacityProperty, gone);
            }
        }

        public static IReadOnlyList<Window> Windows => open;
    }
}
