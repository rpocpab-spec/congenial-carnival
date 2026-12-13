using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Globalization;
using System.Linq;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Interop;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Threading;
using Microsoft.Win32;

namespace MacExplorer
{
    /// <summary>
    /// Центр уведомлений как в Catalina: выезжает справа под строкой меню, вкладки «Сегодня» и «Уведомления»,
    /// уведомления сгруппированы по программам. Фокус не забирает.
    /// </summary>
    sealed class NotificationPanel : Window
    {
        [StructLayout(LayoutKind.Sequential)] struct RECT { public int Left, Top, Right, Bottom; }
        [StructLayout(LayoutKind.Sequential)] struct ACCENT { public int State, Flags; public uint Color; public int Animation; }
        [StructLayout(LayoutKind.Sequential)] struct COMPOSITION { public int Attribute; public IntPtr Data; public int Size; }
        [StructLayout(LayoutKind.Sequential)] struct SIZE { public int W, H; }
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int height, uint flags);
        [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr h, int index);
        [DllImport("user32.dll")] static extern int SetWindowLong(IntPtr h, int index, int value);
        [DllImport("user32.dll")] static extern int GetSystemMetrics(int index);
        [DllImport("user32.dll")] static extern int SetWindowCompositionAttribute(IntPtr h, ref COMPOSITION data);
        [DllImport("dwmapi.dll")] static extern int DwmSetWindowAttribute(IntPtr h, int attr, ref int value, int size);
        [ComImport, Guid("bcc18b79-ba16-442f-80c4-8a59c30c463b"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
        interface IImageFactory { [PreserveSig] int GetImage(SIZE size, int flags, out IntPtr bitmap); }
        [DllImport("shell32.dll", CharSet = CharSet.Unicode, PreserveSig = false)]
        static extern void SHCreateItemFromParsingName(string path, IntPtr context, ref Guid iid, [MarshalAs(UnmanagedType.Interface)] out IImageFactory item);
        [DllImport("gdi32.dll")] static extern bool DeleteObject(IntPtr handle);

        static NotificationPanel current;
        public static bool IsOpen => current != null && !current.leaving;
        static int tab = 1;
        static readonly Dictionary<string, (string Name, ImageSource Icon)> apps = new Dictionary<string, (string, ImageSource)>();
        static readonly CultureInfo Ru = new CultureInfo("ru-RU");

        const double Wide = 344;
        readonly StackPanel list = new StackPanel { Margin = new Thickness(12, 0, 12, 16) };
        IntPtr handle;
        int top, pixels, height, screen;
        bool leaving;
        string shown = "";
        DispatcherTimer refresh;

        static Brush Paint(uint argb) { var b = new SolidColorBrush(Color.FromArgb((byte)(argb >> 24), (byte)(argb >> 16), (byte)(argb >> 8), (byte)argb)); b.Freeze(); return b; }
        static readonly Brush Ink = Paint(0xD9000000), Grey = Paint(0x80000000), Card = Paint(0xB8FFFFFF), Hairline = Paint(0x26000000);

        /// <param name="barHeight">высота строки меню в пикселях</param>
        public static void Toggle(int barHeight)
        {
            if (IsOpen) { Dismiss(); return; }
            current?.Close();
            current = new NotificationPanel(barHeight);
            current.Present();
        }

        public static void Dismiss()
        {
            var panel = current;
            if (panel == null || panel.leaving) return;
            panel.leaving = true;
            panel.refresh.Stop();
            panel.Slide(false, () => { panel.Close(); if (current == panel) current = null; });
        }

        public static bool Contains(int x, int y) => IsOpen && GetWindowRect(current.handle, out var r) && x >= r.Left && x < r.Right && y >= r.Top && y < r.Bottom;
        internal static NotificationPanel Current => current;

        NotificationPanel(int barHeight)
        {
            WindowStyle = WindowStyle.None;
            ResizeMode = ResizeMode.NoResize;
            ShowInTaskbar = false;
            ShowActivated = false;
            Topmost = true;
            WindowStartupLocation = WindowStartupLocation.Manual;
            Left = -20000; Top = -20000; Width = Wide; Height = 400;
            Background = Brushes.Transparent;
            FontFamily = Assets.Font;
            FontSize = 13;
            top = barHeight;

            var tabs = new Grid { Height = 22, Margin = new Thickness(40, 12, 40, 12) };
            tabs.ColumnDefinitions.Add(new ColumnDefinition());
            tabs.ColumnDefinitions.Add(new ColumnDefinition());
            var buttons = new[] { Tab("Сегодня", 0), Tab("Уведомления", 1) };
            void Choose(int n)
            {
                tab = n;
                for (int i = 0; i < 2; i++)
                {
                    buttons[i].Background = i == n ? Paint(0xFF6D6D6D) : Paint(0x99FFFFFF);
                    ((TextBlock)buttons[i].Child).Foreground = i == n ? Brushes.White : Ink;
                }
                shown = "";
                Fill();
            }
            for (int i = 0; i < 2; i++)
            {
                int n = i;
                Grid.SetColumn(buttons[i], i);
                tabs.Children.Add(buttons[i]);
                buttons[i].MouseLeftButtonUp += (s, e) => Choose(n);
            }

            var body = new DockPanel();
            DockPanel.SetDock(tabs, Dock.Top);
            body.Children.Add(tabs);
            body.Children.Add(new ScrollViewer { VerticalScrollBarVisibility = ScrollBarVisibility.Hidden, Content = list });
            Content = new Border { BorderBrush = Hairline, BorderThickness = new Thickness(1, 0, 0, 0), Child = body };

            SourceInitialized += (s, e) =>
            {
                handle = new WindowInteropHelper(this).Handle;
                SetWindowLong(handle, -20, GetWindowLong(handle, -20) | 0x08000000 | 0x00000080);
                HwndSource.FromHwnd(handle).CompositionTarget.BackgroundColor = Colors.Transparent;
                int square = 1, border = unchecked((int)0xFFFFFFFE);
                DwmSetWindowAttribute(handle, 33, ref square, 4);
                DwmSetWindowAttribute(handle, 34, ref border, 4);
                if (!Acrylic()) Background = Paint(0xFFECECEC);
            };
            Choose(tab);
            refresh = new DispatcherTimer { Interval = TimeSpan.FromSeconds(3) };
            refresh.Tick += (s, e) => Fill();
        }

        static Border Tab(string text, int column) => new Border
        {
            CornerRadius = column == 0 ? new CornerRadius(4, 0, 0, 4) : new CornerRadius(0, 4, 4, 0),
            Child = new TextBlock { Text = text, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center }
        };

        bool Acrylic()
        {
            var accent = new ACCENT { State = 4, Flags = 2, Color = 0xC0ECECEC };
            var data = Marshal.AllocHGlobal(Marshal.SizeOf(typeof(ACCENT)));
            Marshal.StructureToPtr(accent, data, false);
            var request = new COMPOSITION { Attribute = 19, Data = data, Size = Marshal.SizeOf(typeof(ACCENT)) };
            var done = SetWindowCompositionAttribute(handle, ref request) != 0;
            Marshal.FreeHGlobal(data);
            return done;
        }

        void Present()
        {
            screen = GetSystemMetrics(0);
            height = GetSystemMetrics(1) - top;
            new WindowInteropHelper(this).EnsureHandle();
            var scale = HwndSource.FromHwnd(handle).CompositionTarget.TransformToDevice.M11;
            pixels = (int)Math.Round(Wide * scale);
            SetWindowPos(handle, (IntPtr)(-1), screen, top, pixels, height, 0x0010);
            Show();
            Slide(true, null);
            refresh.Start();
        }

        // выезжает и уезжает за четверть секунды с торможением
        void Slide(bool into, Action done)
        {
            var clock = Stopwatch.StartNew();
            var step = new DispatcherTimer(DispatcherPriority.Render) { Interval = TimeSpan.FromMilliseconds(10) };
            step.Tick += (s, e) =>
            {
                double t = Math.Min(1, clock.ElapsedMilliseconds / 260.0), eased = 1 - Math.Pow(1 - t, 3);
                int x = screen - (int)Math.Round(pixels * (into ? eased : 1 - eased));
                SetWindowPos(handle, (IntPtr)(-1), x, top, pixels, height, 0x0010);
                if (t < 1) return;
                step.Stop();
                done?.Invoke();
            };
            step.Start();
        }

        static TextBlock Line(string text, double size = 13, Brush ink = null, bool bold = false) => new TextBlock
        {
            Text = text, FontSize = size, Foreground = ink ?? Ink, FontWeight = bold ? FontWeights.SemiBold : FontWeights.Normal, TextWrapping = TextWrapping.Wrap
        };

        static string When(DateTime t) =>
            DateTime.Now - t < TimeSpan.FromMinutes(1) ? "сейчас" :
            t.Date == DateTime.Today ? t.ToString("H:mm") :
            t.Date == DateTime.Today.AddDays(-1) ? "вчера, " + t.ToString("H:mm") : t.ToString("d MMMM", Ru);

        void Fill()
        {
            var notes = tab == 1 ? Notifications.Read() : new List<Note>();
            var key = tab + ":" + DateTime.Today.DayOfYear + ":" + string.Join(",", notes.Select(n => n.Id));
            if (key == shown) return;
            shown = key;
            list.Children.Clear();
            if (tab == 0) { Today(); return; }
            if (notes.Count == 0)
            {
                var empty = Line("Нет уведомлений", 17, Grey);
                empty.HorizontalAlignment = HorizontalAlignment.Center;
                empty.Margin = new Thickness(0, 120, 0, 0);
                list.Children.Add(empty);
                return;
            }
            foreach (var group in notes.GroupBy(n => n.App))
            {
                var app = App(group.Key);
                var head = new DockPanel { Margin = new Thickness(4, 8, 4, 6) };
                var clear = Cross(() => { Notifications.Hide(group.ToList()); shown = ""; Fill(); });
                DockPanel.SetDock(clear, Dock.Right);
                head.Children.Add(clear);
                if (app.Icon != null) head.Children.Add(new Image { Source = app.Icon, Width = 18, Height = 18, Margin = new Thickness(0, 0, 6, 0) });
                var name = Line(app.Name, 12, Grey, true);
                name.VerticalAlignment = VerticalAlignment.Center;
                name.TextWrapping = TextWrapping.NoWrap;
                name.TextTrimming = TextTrimming.CharacterEllipsis;
                head.Children.Add(name);
                list.Children.Add(head);
                foreach (var note in group.Take(4))
                {
                    var text = new StackPanel();
                    var first = new DockPanel();
                    var time = Line(When(note.When), 11, Grey);
                    time.Margin = new Thickness(8, 1, 0, 0);
                    DockPanel.SetDock(time, Dock.Right);
                    first.Children.Add(time);
                    first.Children.Add(Line(note.Title, 13, Ink, true));
                    text.Children.Add(first);
                    if (note.Body.Length > 0) { var b = Line(note.Body); b.MaxHeight = 68; b.TextTrimming = TextTrimming.CharacterEllipsis; text.Children.Add(b); }
                    var card = new Border { CornerRadius = new CornerRadius(6), Background = Card, Padding = new Thickness(10, 8, 10, 9), Margin = new Thickness(0, 0, 0, 6), Child = text };
                    var one = note;
                    var id = group.Key;
                    card.MouseLeftButtonUp += (s, e) => Launch(id);
                    card.MouseRightButtonUp += (s, e) => { Notifications.Hide(new[] { one }); shown = ""; Fill(); };
                    list.Children.Add(card);
                }
            }
        }

        static FrameworkElement Cross(Action click)
        {
            var mark = new Border
            {
                Width = 16, Height = 16, CornerRadius = new CornerRadius(8), Background = Paint(0x26000000),
                Child = new TextBlock { Text = "✕", FontSize = 9, Foreground = Grey, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center }
            };
            mark.MouseLeftButtonUp += (s, e) => click();
            return mark;
        }

        void Today()
        {
            var now = DateTime.Today;
            var weekday = Line(Capital(now.ToString("dddd", Ru)) + ",", 26, Ink);
            weekday.Margin = new Thickness(4, 4, 0, 0);
            list.Children.Add(weekday);
            var date = Line(now.ToString("d MMMM", Ru), 26, Grey);
            date.Margin = new Thickness(4, 0, 0, 16);
            list.Children.Add(date);

            var month = new System.Windows.Controls.Primitives.UniformGrid { Columns = 7 };
            foreach (var d in new[] { "Пн", "Вт", "Ср", "Чт", "Пт", "Сб", "Вс" }) month.Children.Add(Cell(d, Grey, null));
            var start = new DateTime(now.Year, now.Month, 1);
            for (int i = ((int)start.DayOfWeek + 6) % 7; i > 0; i--) month.Children.Add(Cell("", Ink, null));
            for (int d = 1; d <= DateTime.DaysInMonth(now.Year, now.Month); d++)
                month.Children.Add(Cell(d.ToString(), d == now.Day ? Brushes.White : Ink, d == now.Day ? Paint(0xFFE8453C) : null));
            var inside = new StackPanel();
            inside.Children.Add(Line(Capital(now.ToString("MMMM yyyy", Ru)).ToUpper(Ru), 11, Paint(0xFFE8453C), true));
            inside.Children.Add(month);
            list.Children.Add(new Border { CornerRadius = new CornerRadius(6), Background = Card, Padding = new Thickness(10, 8, 10, 8), Child = inside });
        }

        static FrameworkElement Cell(string text, Brush ink, Brush fill) => new Border
        {
            Width = 22, Height = 22, CornerRadius = new CornerRadius(11), Background = fill,
            Child = new TextBlock { Text = text, FontSize = 11, Foreground = ink, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center }
        };

        static string Capital(string s) => s.Length == 0 ? s : char.ToUpper(s[0]) + s.Substring(1);

        /// <summary>Название и значок программы по её идентификатору.</summary>
        static (string Name, ImageSource Icon) App(string id)
        {
            if (apps.TryGetValue(id, out var known)) return known;
            string name = null;
            ImageSource icon = null;
            try
            {
                using var k = Registry.CurrentUser.OpenSubKey(@"Software\Classes\AppUserModelId\" + id);
                name = k?.GetValue("DisplayName") as string;
                if (name != null && name.StartsWith("@")) name = null;
            }
            catch { }
            try
            {
                var shell = Activator.CreateInstance(Type.GetTypeFromProgID("Shell.Application"));
                var folder = shell.GetType().InvokeMember("NameSpace", System.Reflection.BindingFlags.InvokeMethod, null, shell, new object[] { "shell:AppsFolder" });
                var item = folder.GetType().InvokeMember("ParseName", System.Reflection.BindingFlags.InvokeMethod, null, folder, new object[] { id });
                if (item != null)
                {
                    name ??= (string)item.GetType().InvokeMember("Name", System.Reflection.BindingFlags.GetProperty, null, item, null);
                    var iid = typeof(IImageFactory).GUID;
                    SHCreateItemFromParsingName(@"shell:AppsFolder\" + id, IntPtr.Zero, ref iid, out var factory);
                    if (factory.GetImage(new SIZE { W = 36, H = 36 }, 0, out var bitmap) == 0)
                    {
                        icon = Imaging.CreateBitmapSourceFromHBitmap(bitmap, IntPtr.Zero, Int32Rect.Empty, BitmapSizeOptions.FromEmptyOptions());
                        DeleteObject(bitmap);
                    }
                }
            }
            catch { }
            if (string.IsNullOrEmpty(name))
            {
                // «Microsoft.ScreenSketch_8wekyb3d8bbwe!App» → ScreenSketch
                name = id.Split('!')[0].Split('_')[0];
                name = name.Substring(name.LastIndexOf('\\') + 1);
                if (name.Contains(".") && !name.EndsWith(".exe", StringComparison.OrdinalIgnoreCase)) name = name.Substring(name.LastIndexOf('.') + 1);
            }
            return apps[id] = (name, icon);
        }

        static void Launch(string id)
        {
            Dismiss();
            try { Process.Start(new ProcessStartInfo("explorer.exe", "shell:AppsFolder\\" + id) { UseShellExecute = false }); }
            catch { }
        }
    }
}
