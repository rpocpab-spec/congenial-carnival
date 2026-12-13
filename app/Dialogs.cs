using System;
using System.Collections.Generic;
using System.IO;
using System.Diagnostics;
using System.Linq;
using System.Runtime.InteropServices;
using System.Security.AccessControl;
using System.Security.Principal;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Shapes;
using System.Windows.Shell;
using Path = System.IO.Path;

namespace MacExplorer
{
    /// <summary>Окно свойств по образцу Catalina.</summary>
    class InfoWindow : Window
    {
        [DllImport("shlwapi.dll", CharSet = CharSet.Unicode)]
        static extern int AssocQueryString(int flags, int str, string assoc, string extra, StringBuilder result, ref int length);

        static Brush Rgb(byte v) => new SolidColorBrush(Color.FromRgb(v, v, v));

        public InfoWindow(List<string> paths, Action changed)
        {
            Width = 265; SizeToContent = SizeToContent.Height; MaxHeight = 720; ResizeMode = ResizeMode.NoResize;
            WindowStartupLocation = WindowStartupLocation.CenterOwner;
            WindowStyle = WindowStyle.None;
            WindowChrome.SetWindowChrome(this, new WindowChrome { CaptionHeight = 22, ResizeBorderThickness = new Thickness(0), GlassFrameThickness = new Thickness(0, 0, 0, 1), UseAeroCaptionButtons = false });
            FontFamily = Assets.Font; FontSize = 11; Background = Rgb(0xEC);
            var one = paths.Count == 1;
            var path = paths[0];
            var dir = one && Directory.Exists(path);
            var name = one ? Volumes.Name(path) ?? Path.GetFileName(path.TrimEnd('\\')) : "Объектов: " + paths.Count;
            if (name.Length == 0) name = path;
            Title = one ? "Свойства: " + name : "Свойства нескольких объектов";

            var root = new StackPanel();
            var bar = new Grid { Height = 22, Background = Rgb(0xF6) };
            bar.Children.Add(new TextBlock { Text = Title, FontSize = 12, Foreground = Rgb(0x50), HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(68, 0, 24, 0), TextTrimming = TextTrimming.CharacterEllipsis });
            bar.Children.Add(TrafficLights.Make(this, false, false));
            root.Children.Add(bar);

            var head = new DockPanel { Margin = new Thickness(10, 8, 10, 8) };
            var pic = new Image { Source = one ? Item.IconFor(path, Directory.Exists(path), 32) : Assets.Icon("GenericDocumentIcon", "file", 32), Width = 32, Height = 32, Margin = new Thickness(0, 0, 8, 0) };
            head.Children.Add(pic);
            var lines = new StackPanel();
            var top = new DockPanel();
            var total = new TextBlock { FontSize = 13, FontWeight = FontWeights.Bold, Margin = new Thickness(6, 0, 0, 0) };
            DockPanel.SetDock(total, Dock.Right);
            top.Children.Add(total);
            top.Children.Add(new TextBlock { Text = name, FontSize = 13, FontWeight = FontWeights.Bold, TextTrimming = TextTrimming.CharacterEllipsis });
            lines.Children.Add(top);
            var newest = paths.Select(File.GetLastWriteTime).Max();
            lines.Children.Add(new TextBlock { Text = "Изменён: " + Item.FormatDate(newest), Foreground = Rgb(0x6E), Margin = new Thickness(0, 2, 0, 0) });
            head.Children.Add(lines);
            root.Children.Add(head);

            StackPanel Section(string title)
            {
                root.Children.Add(new Rectangle { Height = 1, Fill = Rgb(0xD0) });
                var body = new StackPanel { Margin = new Thickness(10, 2, 10, 8) };
                var mark = new System.Windows.Shapes.Path { Data = Geometry.Parse("M0,0 L8,0 L4,6.5 Z"), Fill = Rgb(0x70), Width = 8, Height = 8, Margin = new Thickness(0, 1, 5, 0), VerticalAlignment = VerticalAlignment.Center };
                var caption = new StackPanel { Orientation = Orientation.Horizontal, Background = Brushes.Transparent, Margin = new Thickness(8, 4, 0, 2) };
                caption.Children.Add(mark);
                caption.Children.Add(new TextBlock { Text = title + ":", FontWeight = FontWeights.SemiBold });
                caption.MouseLeftButtonUp += (s, e) =>
                {
                    var show = body.Visibility != Visibility.Visible;
                    body.Visibility = show ? Visibility.Visible : Visibility.Collapsed;
                    mark.Data = Geometry.Parse(show ? "M0,0 L8,0 L4,6.5 Z" : "M0,0 L6.5,4 L0,8 Z");
                };
                root.Children.Add(caption);
                root.Children.Add(body);
                return body;
            }

            var general = Section("Основные");
            TextBlock Row(string label, string value)
            {
                var g = new Grid { Margin = new Thickness(0, 1, 0, 0) };
                g.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(66) });
                g.ColumnDefinitions.Add(new ColumnDefinition());
                g.Children.Add(new TextBlock { Text = label + ":", TextAlignment = TextAlignment.Right, Margin = new Thickness(0, 0, 5, 0) });
                var v = new TextBlock { Text = value, TextWrapping = TextWrapping.Wrap };
                Grid.SetColumn(v, 1);
                g.Children.Add(v);
                general.Children.Add(g);
                return v;
            }
            var files = paths.Count(File.Exists);
            Row("Тип", !one ? (files == paths.Count ? "Документов: " + files : "Объектов: " + paths.Count) : dir ? "Папка" : Item.From(new FileInfo(path)).Kind);
            var size = Row("Размер", "Подсчёт…");
            var where = Path.GetDirectoryName(path.TrimEnd('\\')) ?? path;
            Row("Где", string.Join(" ▸ ", where.Split(new[] { '\\' }, StringSplitOptions.RemoveEmptyEntries)));
            var created = paths.Select(File.GetCreationTime).ToList();
            Row("Создан", one ? Item.FormatDate(created[0]) : Item.FormatDate(created.Min()) + " – " + Item.FormatDate(created.Max()));
            Row("Изменён", one ? Item.FormatDate(newest) : Item.FormatDate(paths.Select(File.GetLastWriteTime).Min()) + " – " + Item.FormatDate(newest));

            CheckBox Flag(string title, FileAttributes flag)
            {
                var all = paths.All(p => (File.GetAttributes(p) & flag) != 0);
                var box = new CheckBox { Content = title, IsChecked = all, Margin = new Thickness(71, 4, 0, 0) };
                box.Click += (s, e) =>
                {
                    try
                    {
                        foreach (var p in paths)
                        {
                            var a = File.GetAttributes(p);
                            File.SetAttributes(p, box.IsChecked == true ? a | flag : a & ~flag);
                        }
                        changed?.Invoke();
                    }
                    catch (Exception ex) { Alert.Show(null, ex.Message, "Не получилось"); }
                };
                general.Children.Add(box);
                return box;
            }
            Flag("Скрытый", FileAttributes.Hidden);
            Flag("Только чтение", FileAttributes.ReadOnly);

            var naming = Section("Имя и расширение");
            var edit = new TextBox { Text = one ? name : "Объектов: " + paths.Count, IsEnabled = one && path.Length > 3, Padding = new Thickness(2, 1, 2, 1) };
            edit.KeyDown += (s, e) =>
            {
                if (e.Key != Key.Enter) return;
                e.Handled = true;
                try { path = FileOps.Rename(path, edit.Text); paths[0] = path; changed?.Invoke(); }
                catch (Exception ex) { Alert.Show(null, ex.Message, "Не получилось"); }
            };
            naming.Children.Add(edit);

            if (files == paths.Count && paths.Select(p => Path.GetExtension(p).ToLowerInvariant()).Distinct().Count() == 1)
            {
                var opener = Section("Открывать в программе");
                var buffer = new StringBuilder(512);
                int length = buffer.Capacity;
                var ext = Path.GetExtension(path);
                var app = ext.Length > 0 && AssocQueryString(0, 4, ext, null, buffer, ref length) == 0 ? buffer.ToString() : "не выбрана";
                opener.Children.Add(new TextBlock { Text = app + " (по умолчанию)", TextWrapping = TextWrapping.Wrap });
                var change = new Button { Content = "Изменить…", HorizontalAlignment = HorizontalAlignment.Left, Padding = new Thickness(10, 1, 10, 1), Margin = new Thickness(0, 5, 0, 0) };
                change.Click += (s, e) => Process.Start("rundll32.exe", "shell32.dll,OpenAs_RunDLL " + path);
                opener.Children.Add(change);
            }

            var access = Section("Права доступа");
            var table = new StackPanel { Background = Brushes.White };
            void Line(string who, string what, Brush back)
            {
                var g = new Grid { Height = 14, Background = back };
                g.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(140) });
                g.ColumnDefinitions.Add(new ColumnDefinition());
                g.Children.Add(new TextBlock { Text = who, Margin = new Thickness(5, 0, 0, 0), TextTrimming = TextTrimming.CharacterEllipsis });
                var v = new TextBlock { Text = what };
                Grid.SetColumn(v, 1);
                g.Children.Add(v);
                table.Children.Add(g);
            }
            Line("Имя", "Привилегии", Rgb(0xF2));
            try
            {
                FileSystemSecurity security = Directory.Exists(path) ? (FileSystemSecurity)Directory.GetAccessControl(path) : File.GetAccessControl(path);
                var rules = security.GetAccessRules(true, true, typeof(NTAccount)).Cast<FileSystemAccessRule>()
                    .Where(r => r.AccessControlType == AccessControlType.Allow)
                    .GroupBy(r => r.IdentityReference.Value).Take(5);
                var n = 0;
                foreach (var g in rules)
                {
                    var write = g.Any(r => (r.FileSystemRights & FileSystemRights.WriteData) != 0);
                    Line(g.Key.Split('\\').Last(), write ? "Чтение и запись" : "Только чтение", ++n % 2 == 0 ? Rgb(0xF5) : Brushes.White);
                }
            }
            catch (Exception ex) { Line(ex.Message, "", Brushes.White); }
            access.Children.Add(new Border { BorderBrush = Rgb(0xC8), BorderThickness = new Thickness(1), Child = table });

            Content = new ScrollViewer { Content = root, VerticalScrollBarVisibility = ScrollBarVisibility.Auto };
            KeyDown += (s, e) => { if (e.Key == Key.Escape) Close(); };

            var closed = false;
            Closed += (s, e) => closed = true;
            var list = paths.ToList();
            Task.Run(() =>
            {
                long bytes = 0; int count = 0;
                var queue = new Queue<FileSystemInfo>(list.Select(p => Directory.Exists(p) ? (FileSystemInfo)new DirectoryInfo(p) : new FileInfo(p)));
                while (queue.Count > 0 && !closed)
                {
                    try
                    {
                        var f = queue.Dequeue();
                        if (f is FileInfo fi) { bytes += fi.Length; count++; }
                        else if ((f.Attributes & FileAttributes.ReparsePoint) == 0)
                            foreach (var c in ((DirectoryInfo)f).EnumerateFileSystemInfos()) queue.Enqueue(c);
                    }
                    catch { }
                }
                Dispatcher.BeginInvoke((Action)(() =>
                {
                    total.Text = Item.FormatSize(bytes);
                    size.Text = bytes.ToString("N0") + " байт, файлов: " + count;
                }));
            });
        }
    }

    /// <summary>Три кнопки окна, как в Catalina: значки при наведении, серые в неактивном окне и когда действие недоступно.</summary>
    static class TrafficLights
    {
        public static StackPanel Make(Window window, bool canMinimize, bool canZoom)
        {
            var row = new StackPanel { Orientation = Orientation.Horizontal, Margin = new Thickness(8, 0, 0, 0), HorizontalAlignment = HorizontalAlignment.Left, VerticalAlignment = VerticalAlignment.Center, Background = Brushes.Transparent };
            WindowChrome.SetIsHitTestVisibleInChrome(row, true);
            var buttons = new System.Collections.Generic.List<(Ellipse Dot, System.Windows.Shapes.Path Sign, Color Color, bool Enabled)>();
            void Add(Color color, string sign, bool enabled, Action act)
            {
                var cell = new Grid { Width = 12, Height = 12, Margin = new Thickness(0, 0, 8, 0) };
                var dot = new Ellipse { Stroke = new SolidColorBrush(Color.FromArgb(0x20, 0, 0, 0)), StrokeThickness = 0.5 };
                var path = new System.Windows.Shapes.Path { Data = Geometry.Parse(sign), Stroke = new SolidColorBrush(Color.FromArgb(0x80, 0, 0, 0)), StrokeThickness = 1.3, IsHitTestVisible = false, Visibility = Visibility.Hidden };
                cell.Children.Add(dot);
                cell.Children.Add(path);
                if (enabled) dot.MouseLeftButtonUp += (s, e) => act();
                row.Children.Add(cell);
                buttons.Add((dot, path, color, enabled));
            }
            Add(Color.FromRgb(0xFF, 0x5F, 0x57), "M3.5,3.5 L8.5,8.5 M8.5,3.5 L3.5,8.5", true, window.Close);
            Add(Color.FromRgb(0xFE, 0xBC, 0x2E), "M2.5,6 L9.5,6", canMinimize, () => window.WindowState = WindowState.Minimized);
            Add(Color.FromRgb(0x28, 0xC8, 0x40), "M2.5,6 L9.5,6 M6,2.5 L6,9.5", canZoom, () => window.WindowState = window.WindowState == WindowState.Maximized ? WindowState.Normal : WindowState.Maximized);
            void Paint()
            {
                foreach (var b in buttons)
                    b.Dot.Fill = new SolidColorBrush(b.Enabled && (window.IsActive || row.IsMouseOver) ? b.Color : Color.FromRgb(0xD5, 0xD5, 0xD5));
            }
            row.MouseEnter += (s, e) => { foreach (var b in buttons) if (b.Enabled) b.Sign.Visibility = Visibility.Visible; Paint(); };
            row.MouseLeave += (s, e) => { foreach (var b in buttons) b.Sign.Visibility = Visibility.Hidden; Paint(); };
            window.Activated += (s, e) => Paint();
            window.Deactivated += (s, e) => Paint();
            window.Loaded += (s, e) => Paint();
            Paint();
            return row;
        }
    }

    /// <summary>Сообщение в стиле macOS вместо окна Windows.</summary>
    static class Alert
    {
        public static void Show(Window owner, string text, string title)
        {
            owner = owner ?? Application.Current.Windows.OfType<Window>().FirstOrDefault(w => w.IsActive);
            var panel = new StackPanel { Margin = new Thickness(20) };
            panel.Children.Add(new TextBlock { Text = title == "MacExplorer" ? "Проводник" : title, FontWeight = FontWeights.Bold, FontSize = 13, Margin = new Thickness(0, 0, 0, 6) });
            panel.Children.Add(new TextBlock { Text = text, FontSize = 12, TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0, 0, 0, 16) });
            var ok = MainWindow.MacButton("OK", 80, true);
            ok.HorizontalAlignment = HorizontalAlignment.Right;
            ok.IsDefault = ok.IsCancel = true;
            panel.Children.Add(ok);
            var d = new Window
            {
                WindowStyle = WindowStyle.None, ResizeMode = ResizeMode.NoResize, ShowInTaskbar = false, Width = 400, SizeToContent = SizeToContent.Height,
                FontFamily = Assets.Font, WindowStartupLocation = owner != null ? WindowStartupLocation.CenterOwner : WindowStartupLocation.CenterScreen,
                Content = new Border { Child = panel, Background = new SolidColorBrush(Color.FromRgb(0xEC, 0xEC, 0xEC)), BorderBrush = new SolidColorBrush(Color.FromRgb(0xB0, 0xB0, 0xB0)), BorderThickness = new Thickness(1) }
            };
            if (owner != null) d.Owner = owner;
            ok.Click += (s, e) => d.Close();
            d.ShowDialog();
        }
    }

    /// <summary>Быстрый просмотр как в Catalina: своя серая шапка, без рамки и значка Windows.</summary>
    class PreviewWindow : Window
    {
        public PreviewWindow(Item item)
        {
            Title = item.Name; Width = 640; Height = 480; MinWidth = 320; MinHeight = 240; FontFamily = Assets.Font; FontSize = 13;
            WindowStyle = WindowStyle.None; ShowInTaskbar = false; UseLayoutRounding = true;
            WindowStartupLocation = WindowStartupLocation.CenterOwner;
            WindowChrome.SetWindowChrome(this, new WindowChrome { CaptionHeight = 38, ResizeBorderThickness = new Thickness(5), GlassFrameThickness = new Thickness(0, 0, 0, 1), CornerRadius = new CornerRadius(0), UseAeroCaptionButtons = false });
            KeyDown += (s, e) => { if (e.Key == Key.Escape || e.Key == Key.Space) { e.Handled = true; Close(); } };

            var bar = new DockPanel { Height = 38, LastChildFill = true, Background = new LinearGradientBrush(Color.FromRgb(0xEA, 0xEA, 0xEA), Color.FromRgb(0xDA, 0xDA, 0xDA), 90) };
            var lights = TrafficLights.Make(this, false, true);
            DockPanel.SetDock(lights, Dock.Left);
            bar.Children.Add(lights);
            var open = MainWindow.MacButton("Открыть", 86);
            open.Margin = new Thickness(0, 0, 10, 0);
            open.Click += (s, e) =>
            {
                try { Process.Start(new ProcessStartInfo(item.Path) { UseShellExecute = true }); Close(); }
                catch (Exception ex) { Alert.Show(this, ex.Message, "Не получилось"); }
            };
            DockPanel.SetDock(open, Dock.Right);
            bar.Children.Add(open);
            bar.Children.Add(new TextBlock { Text = item.Name, FontWeight = FontWeights.SemiBold, Foreground = new SolidColorBrush(Color.FromRgb(0x3A, 0x3A, 0x3A)), VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(12, 0, 12, 0), TextTrimming = TextTrimming.CharacterEllipsis });
            var top = new Border { Child = bar, BorderBrush = new SolidColorBrush(Color.FromRgb(0xB4, 0xB4, 0xB4)), BorderThickness = new Thickness(0, 0, 0, 1) };

            var root = new DockPanel { Background = Brushes.White };
            DockPanel.SetDock(top, Dock.Top);
            root.Children.Add(top);
            root.Children.Add(Body(item));
            Content = root;
            StateChanged += (s, e) => root.Margin = new Thickness(WindowState == WindowState.Maximized ? 7 : 0);
        }

        static UIElement Body(Item item)
        {
            var text = new[] { "txt", "md", "log", "json", "xml", "csv", "ini", "cfg", "cs", "js", "ts", "py", "html", "css", "yml", "yaml", "bat", "ps1", "h", "m", "c", "cpp" };
            if (!item.IsDir && Item.IsImage(item.Path) && Item.LoadImage(item.Path, 1280) is var img && img != null)
                return new Image { Source = img, Margin = new Thickness(12), StretchDirection = StretchDirection.DownOnly };
            if (!item.IsDir && text.Contains(item.Ext))
            {
                string body;
                try
                {
                    using var r = new StreamReader(item.Path);
                    var buf = new char[100000];
                    body = new string(buf, 0, r.ReadBlock(buf, 0, buf.Length));
                }
                catch (Exception ex) { body = ex.Message; }
                return new TextBox { Text = body, IsReadOnly = true, IsReadOnlyCaretVisible = false, Focusable = false, BorderThickness = new Thickness(0), Padding = new Thickness(10), TextWrapping = TextWrapping.Wrap, VerticalScrollBarVisibility = ScrollBarVisibility.Auto, FontFamily = new FontFamily("Consolas") };
            }
            var p = new StackPanel { VerticalAlignment = VerticalAlignment.Center };
            p.Children.Add(new Image { Source = item.Icon, Width = 160, Height = 160 });
            p.Children.Add(new TextBlock { Text = item.Name, FontSize = 18, HorizontalAlignment = HorizontalAlignment.Center, Margin = new Thickness(0, 12, 0, 4) });
            p.Children.Add(new TextBlock { Text = item.Kind + (item.IsDir ? "" : " — " + item.SizeText), Foreground = Brushes.Gray, HorizontalAlignment = HorizontalAlignment.Center });
            return p;
        }
    }
}
