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
        [StructLayout(LayoutKind.Sequential)] struct SIZE { public int W, H; }
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int height, uint flags);
        [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr h, int index);
        [DllImport("user32.dll")] static extern int SetWindowLong(IntPtr h, int index, int value);
        [DllImport("user32.dll")] static extern int GetSystemMetrics(int index);
        [DllImport("dwmapi.dll")] static extern int DwmSetWindowAttribute(IntPtr h, int attr, ref int value, int size);
        [ComImport, Guid("bcc18b79-ba16-442f-80c4-8a59c30c463b"), InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
        interface IImageFactory { [PreserveSig] int GetImage(SIZE size, int flags, out IntPtr bitmap); }
        [DllImport("shell32.dll", CharSet = CharSet.Unicode, PreserveSig = false)]
        static extern void SHCreateItemFromParsingName(string path, IntPtr context, ref Guid iid, [MarshalAs(UnmanagedType.Interface)] out IImageFactory item);
        [DllImport("gdi32.dll")] static extern bool DeleteObject(IntPtr handle);

        static NotificationPanel current;
        public static bool IsOpen { get { var panel = current; return panel != null && !panel.leaving; } }
        static int tab = 1;
        static readonly Dictionary<string, (string Name, ImageSource Icon)> apps = new Dictionary<string, (string, ImageSource)>();
        static readonly CultureInfo Ru = new CultureInfo("ru-RU");

        const double Wide = 344;
        readonly StackPanel list = new StackPanel { Width = 320, Margin = new Thickness(12, 0, 12, 12) };
        IntPtr handle;
        Border behind, surface;
        readonly TranslateTransform still = new TranslateTransform();   // снимок под панелью стоит на месте, пока она едет
        int top, pixels, height, screen;
        bool leaving;
        readonly DateTime born = DateTime.Now;
        string shown = "";
        DispatcherTimer refresh, second;
        Action<DateTime> turnHands;

        static Brush Paint(uint argb) { var b = new SolidColorBrush(Color.FromArgb((byte)(argb >> 24), (byte)(argb >> 16), (byte)(argb >> 8), (byte)argb)); b.Freeze(); return b; }
        static readonly Brush Ink = Paint(0xD9000000), Grey = Paint(0x80000000), Card = Paint(0x80FFFFFF), Hairline = Paint(0x26000000);

        /// <param name="barHeight">высота строки меню в пикселях</param>
        public static void Toggle(int barHeight)
        {
            // второй щелчок, пока панель ещё открывается, её не закрывает
            if (IsOpen) { if ((DateTime.Now - current.born).TotalMilliseconds > 500) Dismiss(); return; }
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
            panel.second.Stop();
            panel.Slide(false, () => { panel.Close(); if (current == panel) current = null; });
        }

        public static bool Contains(int x, int y)
        {
            var panel = current;
            return panel != null && !panel.leaving && GetWindowRect(panel.handle, out var r) && x >= r.Left && x < r.Right && y >= r.Top && y < r.Bottom;
        }
        internal static NotificationPanel Current => current;

        NotificationPanel(int barHeight)
        {
            WindowStyle = WindowStyle.None;
            ResizeMode = ResizeMode.NoResize;
            // непрозрачное окно: фон у панели — готовый снимок, а прозрачное окно WPF перерисовывает
            // целиком процессором, и на ноутбуке выезд превращался в один-два скачка
            ShowInTaskbar = false;
            ShowActivated = false;
            Topmost = true;
            WindowStartupLocation = WindowStartupLocation.Manual;
            Left = -20000; Top = -20000; Width = Wide; Height = 400;
            Background = Paint(0xFFECECEC);
            TextOptions.SetTextRenderingMode(this, TextRenderingMode.Grayscale);
            // без подгонки букв к пикселям: иначе «О», «С» у этого шрифта подпрыгивают над строкой
            TextOptions.SetTextHintingMode(this, TextHintingMode.Animated);
            FontFamily = Assets.Font;
            FontSize = 13;
            top = barHeight;

            var tabs = new Grid { Width = 300, Height = 22, Margin = new Thickness(22, 14, 22, 14) };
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
            // нижняя полоса 44 с шестерёнкой 20 x 20
            var gear = new TextBlock { Text = "\uE713", FontFamily = new FontFamily("Segoe Fluent Icons, Segoe MDL2 Assets"), FontSize = 16, Foreground = Grey, HorizontalAlignment = HorizontalAlignment.Right, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(0, 0, 12, 0) };
            gear.MouseLeftButtonUp += (s, e) => OpenSettings("ms-settings:notifications");
            var footer = new Border { Height = 44, BorderBrush = Hairline, BorderThickness = new Thickness(0, 1, 0, 0), Child = gear };
            DockPanel.SetDock(footer, Dock.Bottom);
            body.Children.Add(footer);
            body.Children.Add(new ScrollViewer { VerticalScrollBarVisibility = ScrollBarVisibility.Hidden, Content = list });
            Content = behind = new Border { Child = surface = new Border { Background = Brushes.Transparent, BorderBrush = Hairline, BorderThickness = new Thickness(1, 0, 0, 0), Child = body } };

            SourceInitialized += (s, e) =>
            {
                handle = new WindowInteropHelper(this).Handle;
                SetWindowLong(handle, -20, GetWindowLong(handle, -20) | 0x08000000 | 0x00000080);
                int square = 1, noLine = unchecked((int)0xFFFFFFFE);
                DwmSetWindowAttribute(handle, 33, ref square, 4);
                DwmSetWindowAttribute(handle, 34, ref noLine, 4);
            };
            Choose(tab);
            refresh = new DispatcherTimer { Interval = TimeSpan.FromSeconds(3) };
            refresh.Tick += (s, e) => Fill();
            second = new DispatcherTimer { Interval = TimeSpan.FromSeconds(1) };
            second.Tick += (s, e) => turnHands?.Invoke(DateTime.Now);
            second.Start();
        }

        static Border Tab(string text, int column) => new Border
        {
            CornerRadius = column == 0 ? new CornerRadius(4, 0, 0, 4) : new CornerRadius(0, 4, 4, 0),
            Child = new TextBlock { Text = text, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center }
        };

        void Present()
        {
            screen = GetSystemMetrics(0);
            height = GetSystemMetrics(1) - top;
            new WindowInteropHelper(this).EnsureHandle();
            var scale = HwndSource.FromHwnd(handle).CompositionTarget.TransformToDevice.M11;
            pixels = (int)Math.Round(Wide * scale);
            var snapshot = Vibrancy.Behind(screen - pixels, top, pixels, height, true);
            if (snapshot != null) { snapshot.Transform = still; behind.Background = snapshot; }
            else surface.Background = Paint(0xF2ECECEC);   // экран снять нельзя — просто светлый фон
            still.X = -pixels / scale;
            SetWindowPos(handle, (IntPtr)(-1), screen, top, pixels, height, 0x0010);
            Show();
            Slide(true, null);
            refresh.Start();
        }

        internal static int LastSlideFrames;   // для проверки: сколько кадров было в последнем выезде

        // выезжает и уезжает за четверть секунды с торможением, по кадрам экрана
        void Slide(bool into, Action done)
        {
            var scale = PresentationSource.FromVisual(this).CompositionTarget.TransformToDevice.M11;
            var clock = new Stopwatch();
            double passed = 0, last = 0;
            int warm = 2, frames = 0;
            var rendering = TimeSpan.Zero;
            EventHandler step = null;
            step = (s, e) =>
            {
                var now = ((RenderingEventArgs)e).RenderingTime;
                if (now == rendering) return;
                rendering = now;
                // первые кадры уходят на отрисовку содержимого: их в счёт выезда не берём
                if (warm > 0) { warm--; if (warm == 0) clock.Start(); return; }
                // задержавшийся кадр не должен проглотить половину пути
                passed += Math.Min(34, clock.Elapsed.TotalMilliseconds - last);
                last = clock.Elapsed.TotalMilliseconds;
                double t = Math.Min(1, passed / 260.0), eased = 1 - Math.Pow(1 - t, 3);
                int x = screen - (int)Math.Round(pixels * (into ? eased : 1 - eased));
                SetWindowPos(handle, (IntPtr)(-1), x, top, pixels, height, 0x0010);
                still.X = -(x - (screen - pixels)) / scale;
                frames++;
                if (t < 1) return;
                CompositionTarget.Rendering -= step;
                LastSlideFrames = frames;
                done?.Invoke();
            };
            CompositionTarget.Rendering += step;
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
            var key = tab + ":" + Weather.Latest?.Taken.Ticks + ":" + DateTime.Today.DayOfYear + ":" + string.Join(",", notes.Select(n => n.Id));
            if (key == shown) return;
            shown = key;
            list.Children.Clear();
            turnHands = null;
            if (tab == 0) { Today(); return; }
            if (notes.Count == 0)
            {
                var empty = Line("Нет новых уведомлений", 17, Grey);
                empty.HorizontalAlignment = HorizontalAlignment.Center;
                empty.Margin = new Thickness(0, 120, 0, 0);
                list.Children.Add(empty);
                return;
            }
            foreach (var day in notes.GroupBy(n => n.When.Date))
            {
                var all = day.ToList();
                var head = new Grid { Height = 44 };
                var title = Line(Day(day.Key), 22, Grey);
                title.VerticalAlignment = VerticalAlignment.Center;
                title.Margin = new Thickness(18, 0, 0, 0);
                head.Children.Add(title);
                var clearDay = Cross(() => { Notifications.Hide(all); shown = ""; Fill(); });
                clearDay.HorizontalAlignment = HorizontalAlignment.Right;
                clearDay.Margin = new Thickness(0, 0, 8, 0);
                head.Children.Add(clearDay);
                list.Children.Add(head);
                foreach (var group in day.GroupBy(n => n.App))
                {
                    var app = App(group.Key);
                    var these = group.ToList();
                    var card = new StackPanel();
                    var icon = new Image { Source = app.Icon };
                    card.Children.Add(Header(icon, app.Name, When(these[0].When), () => { Notifications.Hide(these); shown = ""; Fill(); }));
                    foreach (var note in these.Take(4))
                    {
                        var text = new StackPanel();
                        var first = Line(note.Title, 12, Ink, true);
                        text.Children.Add(first);
                        if (note.Body.Length > 0) { var b = Line(note.Body, 12, Grey); b.MaxHeight = 50; b.TextTrimming = TextTrimming.CharacterEllipsis; text.Children.Add(b); }
                        var row = new Border { BorderBrush = Hairline, BorderThickness = new Thickness(0, 1, 0, 0), Background = Brushes.Transparent, Padding = new Thickness(14, 7, 14, 10), MinHeight = 44, Child = text };
                        var one = note;
                        var id = group.Key;
                        row.MouseLeftButtonUp += (s, e) => Launch(id);
                        row.MouseRightButtonUp += (s, e) => { Notifications.Hide(new[] { one }); shown = ""; Fill(); };
                        card.Children.Add(row);
                    }
                    list.Children.Add(Widget(card));
                }
            }
        }

        static string Day(DateTime date) => date == DateTime.Today ? "Сегодня" : date == DateTime.Today.AddDays(-1) ? "Вчера" : Capital(date.ToString("d MMMM", Ru));

        static FrameworkElement Cross(Action click)
        {
            var mark = new Border
            {
                Width = 14, Height = 14, CornerRadius = new CornerRadius(7), Background = Paint(0x26000000),
                Child = new TextBlock { Text = "✕", FontSize = 8, Foreground = Grey, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center }
            };
            mark.MouseLeftButtonUp += (s, e) => click();
            return mark;
        }

        // Разметка из прошивки: виджет 320 в ширину, заголовок 26 (значок 14 с отступом 8, подпись 12 с отступом 28)
        static FrameworkElement Header(FrameworkElement icon, string title, string time = null, Action clear = null)
        {
            var row = new Grid { Height = 26 };
            if (icon != null)
            {
                icon.Width = icon.Height = 14;
                icon.HorizontalAlignment = HorizontalAlignment.Left;
                icon.Margin = new Thickness(8, 0, 0, 0);
                row.Children.Add(icon);
            }
            var name = Line(title.ToUpper(Ru), 12, Grey);
            name.FontWeight = FontWeights.Medium;
            name.TextWrapping = TextWrapping.NoWrap;
            name.TextTrimming = TextTrimming.CharacterEllipsis;
            name.VerticalAlignment = VerticalAlignment.Center;
            name.Margin = new Thickness(28, 0, 70, 0);
            row.Children.Add(name);
            if (time != null)
            {
                var when = Line(time, 11, Grey);
                when.HorizontalAlignment = HorizontalAlignment.Right;
                when.VerticalAlignment = VerticalAlignment.Center;
                when.Margin = new Thickness(0, 0, clear == null ? 8 : 26, 0);
                row.Children.Add(when);
            }
            if (clear != null)
            {
                var mark = Cross(clear);
                mark.HorizontalAlignment = HorizontalAlignment.Right;
                mark.Margin = new Thickness(0, 0, 8, 0);
                row.Children.Add(mark);
            }
            return row;
        }

        /// <summary>
        /// «Night Shift» и «Не беспокоить»: строка 44, значок, подпись 12 и переключатель Catalina 42 × 24
        /// с правым краем на 311 из 320. Щелчок по подписи открывает настройки Windows.
        /// </summary>
        static FrameworkElement Option(string image, double size, string title, string settings, bool? on, Func<bool, bool> set)
        {
            var row = new Grid { Height = 44, Background = Brushes.Transparent };
            var icon = new Image { Source = Assets.Embedded(image), Width = size, Height = size, HorizontalAlignment = HorizontalAlignment.Left, Margin = new Thickness(16 - size / 2, 0, 0, 0) };
            row.Children.Add(icon);
            var text = new StackPanel { VerticalAlignment = VerticalAlignment.Center, HorizontalAlignment = HorizontalAlignment.Left, Margin = new Thickness(29, 0, 0, 0), Background = Brushes.Transparent };
            var name = Line(title, 12);
            name.FontWeight = FontWeights.Medium;
            var note = Line("Включено", 11, Grey);
            text.Children.Add(name);
            text.Children.Add(note);
            text.MouseLeftButtonUp += (s, e) => OpenSettings(settings);
            row.Children.Add(text);

            bool state = on == true;
            var track = new Image { Width = 42, Height = 24 };
            var knob = new Image { Source = Assets.Embedded("NCSwitchKnob"), Width = 25, Height = 24 };
            var move = new TranslateTransform(state ? 17 : 0, 0);
            knob.RenderTransform = move;
            var toggle = new Canvas { Width = 42, Height = 24, HorizontalAlignment = HorizontalAlignment.Left, Margin = new Thickness(269, 0, 0, 0), Background = Brushes.Transparent, Tag = title };
            toggle.Children.Add(track);
            toggle.Children.Add(knob);
            void Show()
            {
                track.Source = Assets.Embedded(state ? "NCSwitchOn" : "NCSwitchOff");
                note.Visibility = state ? Visibility.Visible : Visibility.Collapsed;
            }
            Show();
            toggle.MouseLeftButtonUp += (s, e) =>
            {
                if (!set(!state)) { OpenSettings(settings); return; }
                state = !state;
                Show();
                move.BeginAnimation(TranslateTransform.XProperty, new System.Windows.Media.Animation.DoubleAnimation(state ? 17 : 0, TimeSpan.FromMilliseconds(160)));
            };
            row.Children.Add(toggle);
            return row;
        }

        static Border Widget(FrameworkElement inside) => new Border { CornerRadius = new CornerRadius(5), Background = Card, Margin = new Thickness(0, 0, 0, 8), Child = inside };

        static void OpenSettings(string uri)
        {
            Dismiss();
            try { Process.Start(new ProcessStartInfo(uri) { UseShellExecute = true }); }
            catch (Exception) { }
        }

        void Today()
        {
            var now = DateTime.Today;
            var options = new StackPanel();
            options.Children.Add(Option("night_shift", 20, "NIGHT SHIFT", "ms-settings:nightlight", Toggles.NightShift, Toggles.SetNightShift));
            options.Children.Add(new System.Windows.Shapes.Rectangle { Height = 1, Fill = Hairline, Margin = new Thickness(29, 0, 0, 0) });
            options.Children.Add(Option("DNDMoon", 14, "НЕ БЕСПОКОИТЬ", "ms-settings:quiethours", Toggles.DoNotDisturb, Toggles.SetDoNotDisturb));
            list.Children.Add(Widget(options));

            var date = Line(Capital(now.ToString("dddd", Ru)) + ",\n" + now.ToString("d MMMM", Ru), 34, Grey);
            date.FontWeight = FontWeights.Light;
            date.LineHeight = 37;
            date.Margin = new Thickness(30, 22, 0, 24);
            list.Children.Add(date);

            WeatherWidget();

            var calendar = new StackPanel();
            calendar.Children.Add(Header(Glyph("\uE787"), "Календарь"));
            var none = Line("Сегодня нет событий", 12, Grey);
            none.Margin = new Thickness(14, 6, 14, 12);
            calendar.Children.Add(none);
            list.Children.Add(Widget(calendar));

            var clock = new StackPanel();
            clock.Children.Add(Header(new Image { Source = Assets.Embedded("clockwhite_face") }, "Мировое время"));
            clock.Children.Add(Dial(DateTime.Now));
            var city = Line(City(), 11, Grey);
            city.Margin = new Thickness(8, 4, 0, 10);
            city.Width = 76;
            city.TextAlignment = TextAlignment.Center;
            city.HorizontalAlignment = HorizontalAlignment.Left;
            clock.Children.Add(city);
            list.Children.Add(Widget(clock));
        }

        /// <summary>Виджет «Погода»: размеры из WPWeatherLocationViewController и WPWeatherForecastItemViewController.</summary>
        void WeatherWidget()
        {
            var ui = Dispatcher;
            Weather.Refresh(City(), () => ui.BeginInvoke(new Action(() => { if (!leaving) Fill(); })));
            var box = new StackPanel();
            box.Children.Add(Header(new Image { Source = Assets.Embedded("wx_partly") }, "Погода"));
            var f = Weather.Latest;
            if (f == null)
            {
                var none = Line("Прогноз недоступен", 11, Grey);
                none.HorizontalAlignment = HorizontalAlignment.Center;
                none.Margin = new Thickness(0, 14, 0, 18);
                box.Children.Add(none);
                list.Children.Add(Widget(box));
                return;
            }
            void Put(Canvas on, FrameworkElement what, double x, double y) { Canvas.SetLeft(what, x); Canvas.SetTop(what, y); on.Children.Add(what); }
            var top = new Canvas { Width = 320, Height = 48 };
            Put(top, Line(f.Taken.ToString("H:mm"), 11, Grey), 15, 7);
            Put(top, Line(f.City, 13), 15, 22);
            Put(top, new Image { Source = Assets.Embedded(Forecast.Icon(f.Code, f.Day)), Width = 28, Height = 28 }, 211, 10);
            var now = Line(f.Degrees + "°", 34);
            now.Width = 70;
            now.TextAlignment = TextAlignment.Right;
            Put(top, now, 235, 2);
            box.Children.Add(top);
            box.Children.Add(new System.Windows.Shapes.Rectangle { Height = 1, Fill = Hairline, Margin = new Thickness(16, 0, 16, 0) });
            var strip = new Canvas { Width = 320, Height = 100 };
            for (int i = 0; i < f.Hours.Count; i++)
            {
                var h = f.Hours[i];
                double x = 16 + i * 48;
                void Centered(string s, double size, double y, Brush ink)
                {
                    var t = Line(s, size, ink);
                    t.Width = 48;
                    t.TextAlignment = TextAlignment.Center;
                    Put(strip, t, x, y);
                }
                Centered(h.At.ToString("H:00"), 12, 7, Ink);
                if (h.Chance >= 10) Centered(h.Chance / 10 * 10 + "%", 10, 26, Ink);
                Put(strip, new Image { Source = Assets.Embedded(Forecast.Icon(h.Code, h.Day)), Width = 28, Height = 28 }, x + 10, 41);
                Centered(h.Degrees + "°", 13, 73, Ink);
            }
            box.Children.Add(strip);
            list.Children.Add(Widget(box));
        }

        static TextBlock Glyph(string code) => new TextBlock { Text = code, FontFamily = new FontFamily("Segoe Fluent Icons, Segoe MDL2 Assets"), FontSize = 12, Foreground = Grey };

        static string City()
        {
            var name = TimeZoneInfo.Local.DisplayName;
            int at = name.IndexOf(") ", StringComparison.Ordinal);
            if (at >= 0) name = name.Substring(at + 2);
            return name.Split(',')[0].Trim();
        }

        /// <summary>Часы из виджета «Мировое время»: циферблат 60 и стрелки из прошивки, ночью циферблат тёмный.</summary>
        FrameworkElement Dial(DateTime now)
        {
            var dial = new Canvas { Width = 60, Height = 60, HorizontalAlignment = HorizontalAlignment.Left, Margin = new Thickness(16, 6, 0, 0) };
            var look = now.Hour >= 6 && now.Hour < 18 ? "clockwhite_" : "clockblack_";
            Image Part(string part, double w, double h, double below, RotateTransform turn)
            {
                var image = new Image { Source = Assets.Embedded(look + part), Width = w, Height = h };
                Canvas.SetLeft(image, 30 - w / 2);
                Canvas.SetTop(image, 30 + below - h);
                if (turn != null) { turn.CenterX = w / 2; turn.CenterY = h - below; image.RenderTransform = turn; }
                dial.Children.Add(image);
                return image;
            }
            var hour = new RotateTransform();
            var minute = new RotateTransform();
            var seconds = new RotateTransform();
            Part("face", 60, 60, 30, null);
            Part("hourhand", 4, 13, 2, hour);
            Part("minutehand", 4, 20, 2, minute);
            Part("pin", 4, 4, 2, null);
            Part("secondhand", 3, 28, 7, seconds);
            Part("secondpin", 2, 2, 1, null);
            void Turn(DateTime t)
            {
                hour.Angle = (t.Hour % 12 + t.Minute / 60.0) * 30;
                minute.Angle = (t.Minute + t.Second / 60.0) * 6;
                seconds.Angle = t.Second * 6;
            }
            Turn(now);
            turnHands = Turn;
            return dial;
        }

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

        /// <summary>Названия и значки узнаются заранее, чтобы первое открытие не тянулось.</summary>
        internal static void Prepare()
        {
            foreach (var id in Notifications.Read().Select(n => n.App).Distinct().ToList()) App(id);
        }

        static void Launch(string id)
        {
            Dismiss();
            try { Process.Start(new ProcessStartInfo("explorer.exe", "shell:AppsFolder\\" + id) { UseShellExecute = false }); }
            catch { }
        }
    }
}
