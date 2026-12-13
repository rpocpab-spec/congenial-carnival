using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Interop;
using System.Windows.Markup;
using System.Windows.Media;
using System.Windows.Shell;
using System.Windows.Threading;

namespace MacExplorer
{
    /// <summary>Что попросила программа, открывшая окно.</summary>
    class PickRequest
    {
        const uint OverwritePrompt = 0x2, PickFolders = 0x20, AllowMultiSelect = 0x200, FileMustExist = 0x1000, ShowHidden = 0x10000000;

        public bool Save;
        public uint Options;
        public IntPtr Owner;
        public string Client = "", Guid = "", Title = "", Ok = "", Label = "", Name = "", Folder = "", DefaultFolder = "", DefExt = "";
        public int Type = 1;
        public List<(string Name, string Spec)> Filters = new List<(string, string)>();
        public string ResultFile;
        public bool Answered;

        public bool Folders => (Options & PickFolders) != 0;
        public bool Multi => !Save && (Options & AllowMultiSelect) != 0;
        public bool Overwrite => (Options & OverwritePrompt) != 0;
        public bool MustExist => (Options & FileMustExist) != 0;
        public bool Hidden => (Options & ShowHidden) != 0;
        public string ClientKey => Client + Guid;

        public static PickRequest Read(string file, string resultFile)
        {
            var r = new PickRequest { ResultFile = resultFile };
            foreach (var line in File.ReadAllLines(file))
            {
                int eq = line.IndexOf('=');
                if (eq < 0) continue;
                string key = line.Substring(0, eq), v = line.Substring(eq + 1);
                switch (key)
                {
                    case "mode": r.Save = v == "save"; break;
                    case "options": uint.TryParse(v, out r.Options); break;
                    case "owner": if (long.TryParse(v, out var h)) r.Owner = new IntPtr(h); break;
                    case "client": r.Client = v; break;
                    case "guid": r.Guid = v; break;
                    case "title": r.Title = v; break;
                    case "ok": r.Ok = v.Replace("&", ""); break;
                    case "label": r.Label = v.Replace("&", ""); break;
                    case "name": r.Name = v; break;
                    case "folder": r.Folder = v; break;
                    case "defaultfolder": r.DefaultFolder = v; break;
                    case "defext": r.DefExt = v.TrimStart('.'); break;
                    case "type": int.TryParse(v, out r.Type); break;
                    case "filter":
                        var p = v.Split('\t');
                        if (p.Length == 2) r.Filters.Add((p[0], p[1]));
                        break;
                }
            }
            r.Type = r.Filters.Count == 0 ? 1 : Math.Max(1, Math.Min(r.Filters.Count, r.Type));
            return r;
        }

        public void Answer(IList<string> paths, string folder, string name)
        {
            if (Answered) return;
            Answered = true;
            var lines = new List<string>();
            if (paths != null && paths.Count > 0)
            {
                lines.Add("ok");
                lines.Add("type=" + Type);
                lines.Add("folder=" + folder);
                lines.Add("name=" + name);
                lines.AddRange(paths.Select(p => "path=" + p));
            }
            else lines.Add("cancel");
            File.WriteAllLines(ResultFile, lines, System.Text.Encoding.Unicode);
        }

        /// <summary>Подходит ли имя файла под выбранный тип.</summary>
        public bool Matches(string name)
        {
            if (Filters.Count == 0) return true;
            foreach (var mask in Filters[Type - 1].Spec.Split(';').Select(s => s.Trim()).Where(s => s.Length > 0))
            {
                if (mask == "*" || mask == "*.*") return true;
                if (Regex.IsMatch(name, "^" + Regex.Escape(mask).Replace("\\*", ".*").Replace("\\?", ".") + "$", RegexOptions.IgnoreCase)) return true;
            }
            return false;
        }

        /// <summary>Расширение, которое Windows добавила бы к имени без расширения.</summary>
        public string Extension()
        {
            if (DefExt.Length == 0) return "";
            if (Filters.Count > 0)
            {
                var first = Filters[Type - 1].Spec.Split(';')[0].Trim();
                if (first.StartsWith("*.") && first.IndexOfAny(new[] { '*', '?' }, 2) < 0) return first.Substring(1);
            }
            return "." + DefExt;
        }
    }

    /// <summary>Настройки окна выбора: отдельным файлом, чтобы главное окно их не затирало.</summary>
    class PickerPrefs
    {
        public int View = 1;
        public bool Expanded;
        public double Width = 780, Height = 500;
        public Dictionary<string, string> LastFolders = new Dictionary<string, string>(StringComparer.OrdinalIgnoreCase);

        static string FilePath => Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData), "MacExplorer", "picker.txt");

        public static PickerPrefs Load()
        {
            var s = new PickerPrefs();
            try
            {
                foreach (var line in File.ReadAllLines(FilePath))
                {
                    var p = line.Split(new[] { '=' }, 2);
                    if (p.Length != 2) continue;
                    if (p[0] == "view") s.View = Math.Max(0, Math.Min(2, int.Parse(p[1])));
                    if (p[0] == "expanded") s.Expanded = p[1] == "True";
                    if (p[0] == "width") s.Width = int.Parse(p[1]);
                    if (p[0] == "height") s.Height = int.Parse(p[1]);
                    if (p[0] == "last" && p[1].IndexOf('|') > 0) s.LastFolders[p[1].Substring(0, p[1].IndexOf('|'))] = p[1].Substring(p[1].IndexOf('|') + 1);
                }
            }
            catch { }
            return s;
        }

        public void Save()
        {
            try
            {
                Directory.CreateDirectory(Path.GetDirectoryName(FilePath));
                File.WriteAllLines(FilePath, new[] { "view=" + View, "expanded=" + Expanded, "width=" + (int)Width, "height=" + (int)Height }
                    .Concat(LastFolders.Select(p => "last=" + p.Key + "|" + p.Value)));
            }
            catch { }
        }
    }

    static class Picker
    {
        public static void Run(string requestFile, string resultFile)
        {
            var r = PickRequest.Read(requestFile, resultFile);
            var w = new MainWindow(StartFolder(r), r);
            w.Show();
        }

        static string StartFolder(PickRequest r)
        {
            // имя с полным путём задаёт и папку
            try
            {
                if (r.Name.IndexOf('\\') >= 0)
                {
                    var dir = Path.GetDirectoryName(r.Name);
                    r.Name = Path.GetFileName(r.Name);
                    if (Directory.Exists(dir)) return dir;
                }
            }
            catch { }
            var prefs = PickerPrefs.Load();
            prefs.LastFolders.TryGetValue(r.ClientKey, out var last);
            foreach (var f in new[] { r.Folder, last, r.DefaultFolder })
                if (!string.IsNullOrEmpty(f) && Directory.Exists(f)) return f;
            return Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments);
        }
    }

    public partial class MainWindow
    {
        [DllImport("user32.dll")] static extern bool EnableWindow(IntPtr h, bool on);
        [DllImport("user32.dll")] static extern bool IsWindow(IntPtr h);
        [DllImport("user32.dll")] static extern bool SetForegroundWindow(IntPtr h);
        [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out Rect32 r);
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int cx, int cy, uint flags);
        [StructLayout(LayoutKind.Sequential)] struct Rect32 { public int Left, Top, Right, Bottom; }

        internal readonly PickRequest pick;
        PickerPrefs prefs;
        bool saveExpanded;
        int saveTag = -1;
        FrameworkElement pickerTop, pickerBottom, saveRows, navRow;
        Button nameExpand, whereCompact, whereNav, pickOk, pickNew, sideToggle;
        internal TextBox NameField;
        readonly List<Button> pickViews = new List<Button>();
        readonly List<Button> navButtons = new List<Button>();
        double sideBefore = 180;

        bool Compact => pick.Save && !saveExpanded;

        internal bool Selectable(Item i) => pick == null || (pick.Folders ? i.IsDir : i.IsDir || pick.Matches(i.Name));

        // ---------- построение окна ----------

        static T Parse<T>(string xaml) => (T)XamlReader.Parse(xaml.Replace("<ControlTemplate ", "<ControlTemplate xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' "));

        static ControlTemplate buttonTemplate;

        /// <summary>Кнопка Catalina: белая, у главной — синий градиент.</summary>
        internal static Button MacButton(object content, double width, bool primary = false)
        {
            if (buttonTemplate == null)
                buttonTemplate = Parse<ControlTemplate>(
                    "<ControlTemplate TargetType='Button'><Grid>" +
                    "<Border Background='#2A000000' CornerRadius='4' Margin='0,1,0,-1'/>" +
                    "<Border x:Name='b' Background='{TemplateBinding Background}' CornerRadius='4' BorderBrush='#26000000' BorderThickness='0.5'>" +
                    "<ContentPresenter x:Name='c' Margin='{TemplateBinding Padding}' HorizontalAlignment='{TemplateBinding HorizontalContentAlignment}' VerticalAlignment='Center'/></Border>" +
                    "</Grid><ControlTemplate.Triggers>" +
                    "<Trigger Property='IsPressed' Value='True'><Setter TargetName='b' Property='Opacity' Value='0.75'/></Trigger>" +
                    "<Trigger Property='IsEnabled' Value='False'><Setter TargetName='c' Property='TextElement.Foreground' Value='#B2B2B2'/><Setter TargetName='b' Property='Background' Value='#FCFCFC'/></Trigger>" +
                    "</ControlTemplate.Triggers></ControlTemplate>");
            var b = new Button
            {
                Content = content, Width = width, Height = 22, Template = buttonTemplate, FontSize = 13, Focusable = false,
                Foreground = primary ? Brushes.White : Argb(255, 0x1C, 0x1C, 0x1C),
                Background = primary ? new LinearGradientBrush(Color.FromRgb(0x6C, 0xB3, 0xFA), Color.FromRgb(0x08, 0x7D, 0xFF), 90) : (Brush)Brushes.White,
                HorizontalContentAlignment = HorizontalAlignment.Center, Padding = new Thickness(0), VerticalAlignment = VerticalAlignment.Center
            };
            WindowChrome.SetIsHitTestVisibleInChrome(b, true);
            return b;
        }

        static FrameworkElement Chevrons(string data, double w, double h) => new System.Windows.Shapes.Path
        {
            Data = Geometry.Parse(data), Stroke = Argb(255, 0x55, 0x55, 0x55), StrokeThickness = 1.3, Width = w, Height = h,
            Stretch = Stretch.Uniform, VerticalAlignment = VerticalAlignment.Center, HorizontalAlignment = HorizontalAlignment.Center
        };

        /// <summary>Выпадающий список в стиле macOS: кнопка с двойной стрелкой.</summary>
        Button PopupButton(double width, Func<ContextMenu> menu)
        {
            var b = MacButton(null, width);
            b.HorizontalContentAlignment = HorizontalAlignment.Stretch;
            b.Padding = new Thickness(7, 0, 6, 0);
            b.Click += (s, e) => Popup(b, menu());
            return b;
        }

        static void PopupText(Button b, ImageSource icon, string text, Brush dot = null)
        {
            var p = new DockPanel { LastChildFill = true };
            var arrows = Chevrons("M0,3 L3,0 L6,3 M0,7 L3,10 L6,7", 6, 10);
            DockPanel.SetDock(arrows, Dock.Right);
            p.Children.Add(arrows);
            if (icon != null) p.Children.Add(new Image { Source = icon, Width = 16, Height = 16, Margin = new Thickness(0, 0, 5, 0) });
            if (dot != null) p.Children.Add(new System.Windows.Shapes.Ellipse { Width = 10, Height = 10, Fill = dot, Margin = new Thickness(0, 0, 6, 0) });
            p.Children.Add(new TextBlock { Text = text, TextTrimming = TextTrimming.CharacterEllipsis, VerticalAlignment = VerticalAlignment.Center });
            b.Content = p;
        }

        void SetupPicker()
        {
            prefs = PickerPrefs.Load();
            saveExpanded = prefs.Expanded;
            hidden = hidden || pick.Hidden;
            view = prefs.View;
            Toolbar.Visibility = StatusPanel.Visibility = PathPanel.Visibility = Visibility.Collapsed;
            Title = pick.Title.Length > 0 ? pick.Title : pick.Save ? "Сохранить" : "Открыть";
            ShowInTaskbar = pick.Owner == IntPtr.Zero;
            WindowStartupLocation = WindowStartupLocation.Manual;
            if (pick.Owner != IntPtr.Zero) new WindowInteropHelper(this).Owner = pick.Owner;
            else { Left = (SystemParameters.WorkArea.Width - prefs.Width) / 2; Top = 80; }

            var header = new StackPanel { Background = Argb(0xF6, 0xEC, 0xEC, 0xEC) };
            // своё название окна (если программа задала необычное) — строкой сверху
            var plain = new[] { "", "open", "открыть", "открытие", "save as", "save", "сохранить", "сохранить как", "сохранение" };
            if (!plain.Contains(pick.Title.ToLowerInvariant()))
                header.Children.Add(new TextBlock { Text = pick.Title, FontSize = 13, FontWeight = FontWeights.SemiBold, HorizontalAlignment = HorizontalAlignment.Center, Margin = new Thickness(10, 8, 10, 0), TextTrimming = TextTrimming.CharacterEllipsis });
            if (pick.Save) header.Children.Add(saveRows = SaveForm());
            header.Children.Add(navRow = NavRow());
            var top = new Border { Child = header, BorderBrush = Argb(255, 0xC0, 0xC0, 0xC0), BorderThickness = new Thickness(0, 0, 0, 1) };
            pickerTop = top;
            DockPanel.SetDock(top, Dock.Top);
            Root.Children.Insert(0, top);

            var bottom = BottomBar();
            pickerBottom = bottom;
            DockPanel.SetDock(bottom, Dock.Bottom);
            Root.Children.Insert(1, bottom);

            SideColumn.Width = new GridLength(180);
            top.SizeChanged += (s, e) =>
            {
                var chrome = WindowChrome.GetWindowChrome(this);
                if (chrome != null && !chrome.IsFrozen) chrome.CaptionHeight = Math.Max(20, top.ActualHeight - 4);
            };
            ApplyLayout();

            if (pick.Owner != IntPtr.Zero)
            {
                var watch = new DispatcherTimer { Interval = TimeSpan.FromSeconds(1) };
                watch.Tick += (s, e) => { if (!IsWindow(pick.Owner)) { watch.Stop(); Close(); } };
                watch.Start();
            }
            ContentRendered += (s, e) =>
            {
                Activate();
                SetForegroundWindow(new WindowInteropHelper(this).Handle);
                if (pick.Save) FocusNameField(); else active?.Focus();
                AutoPick();
            };
        }

        FrameworkElement SaveForm()
        {
            var g = new Grid { Margin = new Thickness(0, 14, 0, 4), HorizontalAlignment = HorizontalAlignment.Center };
            foreach (var w in new[] { GridLength.Auto, new GridLength(260), new GridLength(32) }) g.ColumnDefinitions.Add(new ColumnDefinition { Width = w });
            void Row(int row, string label, FrameworkElement field)
            {
                g.RowDefinitions.Add(new RowDefinition { Height = new GridLength(30) });
                var t = new TextBlock { Text = label, FontSize = 13, HorizontalAlignment = HorizontalAlignment.Right, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(0, 0, 7, 0) };
                Grid.SetRow(t, row);
                Grid.SetRow(field, row);
                Grid.SetColumn(field, 1);
                g.Children.Add(t);
                g.Children.Add(field);
            }
            NameField = new TextBox
            {
                Text = pick.Name, FontSize = 13, Height = 22, Padding = new Thickness(2, 1, 2, 0), BorderBrush = Argb(255, 0xBF, 0xBF, 0xBF),
                VerticalContentAlignment = VerticalAlignment.Center, VerticalAlignment = VerticalAlignment.Center
            };
            WindowChrome.SetIsHitTestVisibleInChrome(NameField, true);
            NameField.TextChanged += (s, e) => PickerSelected();
            Row(0, pick.Label.Length > 0 ? pick.Label.TrimEnd(':') + ":" : "Сохранить как:", NameField);

            var tags = PopupButton(double.NaN, () =>
            {
                var m = new ContextMenu();
                m.Items.Add(Entry("Без тега", () => SetSaveTag(-1), null, saveTag < 0));
                for (int n = 0; n < TagColors.Length; n++) { int t = n; m.Items.Add(Entry(TagColors[n].Name, () => SetSaveTag(t), null, saveTag == t)); }
                return m;
            });
            PopupText(tags, null, "");
            tagButton = tags;
            Row(1, "Теги:", tags);

            whereCompact = PopupButton(double.NaN, WhereMenu);
            Row(2, "Где:", whereCompact);
            saveRowsGrid = g;
            whereLabel = g.Children.OfType<TextBlock>().Last();

            nameExpand = MacButton(null, 24);
            nameExpand.ToolTip = "Показать или скрыть папки";
            nameExpand.Click += (s, e) => ToggleExpanded();
            Grid.SetColumn(nameExpand, 2);
            nameExpand.HorizontalAlignment = HorizontalAlignment.Right;
            g.Children.Add(nameExpand);
            return g;
        }

        Button tagButton;
        Grid saveRowsGrid;
        TextBlock whereLabel;

        void SetSaveTag(int tag)
        {
            saveTag = tag;
            PopupText(tagButton, null, tag < 0 ? "" : TagColors[tag].Name, tag < 0 ? null : TagBrushFor(tag));
        }

        FrameworkElement NavRow()
        {
            var g = new Grid { Height = 38, Margin = new Thickness(8, 0, 8, 0) };
            foreach (var w in new[] { GridLength.Auto, new GridLength(1, GridUnitType.Star), GridLength.Auto })
                g.ColumnDefinitions.Add(new ColumnDefinition { Width = w });

            var left = new StackPanel { Orientation = Orientation.Horizontal };
            sideToggle = MacButton(Chevrons("M0,0 H14 V11 H0 Z M5,0 V11", 14, 11), 32);
            sideToggle.ToolTip = "Боковая панель";
            sideToggle.Click += (s, e) =>
            {
                if (SideColumn.ActualWidth > 1) { sideBefore = SideColumn.ActualWidth; SideColumn.MinWidth = 0; SideColumn.Width = new GridLength(0); }
                else { SideColumn.Width = new GridLength(sideBefore); SideColumn.MinWidth = 110; }
            };
            left.Children.Add(sideToggle);
            foreach (var (glyph, step, tip) in new[] { (Glyphs.Left, -1, "Назад"), (Glyphs.Right, 1, "Вперёд") })
            {
                var b = MacButton(Chevrons(glyph, 6, 11), 26);
                b.Margin = new Thickness(step < 0 ? 8 : 1, 0, 0, 0);
                b.ToolTip = tip;
                b.Click += (s, e) => Go(step);
                navButtons.Add(b);
                left.Children.Add(b);
            }
            var glyphs = new[] { (Glyphs.Grid, 14.0, 10.0, "Значки"), (Glyphs.Lines, 13, 11, "Список"), (Glyphs.ColumnsView, 16, 11, "Колонки") };
            for (int i = 0; i < 3; i++)
            {
                int n = i;
                var b = MacButton(Chevrons(glyphs[i].Item1, glyphs[i].Item2, glyphs[i].Item3), 29);
                b.Margin = new Thickness(i == 0 ? 8 : 1, 0, 0, 0);
                b.ToolTip = glyphs[i].Item4;
                b.Click += (s, e) => SetView(n);
                pickViews.Add(b);
                left.Children.Add(b);
            }
            g.Children.Add(left);

            whereNav = PopupButton(220, WhereMenu);
            whereNav.HorizontalAlignment = HorizontalAlignment.Center;
            Grid.SetColumn(whereNav, 1);
            g.Children.Add(whereNav);

            var search = SearchPanel;
            ((Panel)search.Parent).Children.Remove(search);
            search.Width = 170;
            search.VerticalAlignment = VerticalAlignment.Center;
            Grid.SetColumn(search, 2);
            g.Children.Add(search);
            return g;
        }

        FrameworkElement BottomBar()
        {
            var g = new Grid { Margin = new Thickness(20, 0, 20, 0), Height = 52 };
            foreach (var w in new[] { GridLength.Auto, new GridLength(1, GridUnitType.Star), GridLength.Auto })
                g.ColumnDefinitions.Add(new ColumnDefinition { Width = w });

            pickNew = MacButton("Новая папка", 108);
            pickNew.Click += (s, e) => Try(NewFolder);
            g.Children.Add(pickNew);

            if (pick.Filters.Count > 1 && !pick.Folders)
            {
                var p = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Center };
                p.Children.Add(new TextBlock { Text = "Тип:", FontSize = 13, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(8, 0, 6, 0) });
                Button type = null;
                type = PopupButton(230, () =>
                {
                    var m = new ContextMenu();
                    for (int i = 1; i <= pick.Filters.Count; i++)
                    {
                        int n = i;
                        m.Items.Add(Entry(pick.Filters[n - 1].Name, () => SetType(n, type), null, pick.Type == n));
                    }
                    return m;
                });
                PopupText(type, null, pick.Filters[pick.Type - 1].Name);
                p.Children.Add(type);
                Grid.SetColumn(p, 1);
                g.Children.Add(p);
            }

            var right = new StackPanel { Orientation = Orientation.Horizontal };
            var cancel = MacButton("Отменить", 92);
            cancel.Click += (s, e) => Close();
            right.Children.Add(cancel);
            var ok = pick.Ok.Length > 0 ? pick.Ok : pick.Save ? "Сохранить" : pick.Folders ? "Выбрать" : "Открыть";
            pickOk = MacButton(ok, Math.Max(92, Math.Min(180, ok.Length * 8 + 30)), true);
            pickOk.Margin = new Thickness(10, 0, 0, 0);
            pickOk.Click += (s, e) => Accept();
            right.Children.Add(pickOk);
            Grid.SetColumn(right, 2);
            g.Children.Add(right);
            return new Border { Child = g, Background = Argb(0xF6, 0xEC, 0xEC, 0xEC), BorderBrush = Argb(255, 0xC0, 0xC0, 0xC0), BorderThickness = new Thickness(0, 1, 0, 0) };
        }

        void SetType(int n, Button b)
        {
            pick.Type = n;
            PopupText(b, null, pick.Filters[n - 1].Name);
            if (pick.Save && NameField.Text.Length > 0)
            {
                var ext = pick.Extension();
                if (ext.Length > 0 && Path.HasExtension(NameField.Text)) NameField.Text = Path.GetFileNameWithoutExtension(NameField.Text) + ext;
            }
            var keep = Selected().Where(Selectable).Select(i => i.Path).ToList();
            Show(Items);
            Select(keep);
        }

        /// <summary>Короткое окно сохранения или развёрнутое с папками.</summary>
        void ApplyLayout()
        {
            var browser = (FrameworkElement)Files.Parent;
            browser.Visibility = navRow.Visibility = Compact ? Visibility.Collapsed : Visibility.Visible;
            pickNew.Visibility = !Compact && (pick.Save || pick.Folders) ? Visibility.Visible : Visibility.Collapsed;
            if (pick.Save)
            {
                whereCompact.Visibility = whereLabel.Visibility = Compact ? Visibility.Visible : Visibility.Collapsed;
                nameExpand.Content = Chevrons(Compact ? "M0,0 L4,4 L8,0" : "M0,4 L4,0 L8,4", 9, 5);
            }
            if (pick.Save) saveRowsGrid.RowDefinitions[2].Height = new GridLength(Compact ? 30 : 0);
            if (Compact)
            {
                MinWidth = MinHeight = 0;
                ResizeMode = ResizeMode.NoResize;
                Width = 500;
                Height = 162 + (((StackPanel)((Border)pickerTop).Child).Children.Count > 2 ? 26 : 0);
            }
            else
            {
                ResizeMode = ResizeMode.CanResize;
                MinWidth = 620; MinHeight = 380;
                Width = Math.Max(620, prefs.Width);
                Height = Math.Max(380, prefs.Height);
            }
        }

        void ToggleExpanded()
        {
            if (!Compact) { prefs.Width = ActualWidth; prefs.Height = ActualHeight; }
            double width = ActualWidth;
            saveExpanded = !saveExpanded;
            prefs.Expanded = saveExpanded;
            ApplyLayout();
            Left += (width - Width) / 2;
        }

        void PickerPlace()
        {
            if (pick.Owner == IntPtr.Zero || !GetWindowRect(pick.Owner, out var r)) return;
            var source = (HwndSource)PresentationSource.FromVisual(this);
            double scale = source.CompositionTarget.TransformToDevice.M11;
            var area = WorkArea(pick.Owner);
            int w = (int)(Width * scale), h = (int)(Height * scale);
            int x = (r.Left + r.Right - w) / 2, y = r.Top + (int)(36 * scale);
            x = Math.Max(area.Left, Math.Min(x, area.Right - w));
            y = Math.Max(area.Top, Math.Min(y, area.Bottom - h));
            SetWindowPos(source.Handle, IntPtr.Zero, x, y, 0, 0, 0x15); // без изменения размера и порядка
        }

        [DllImport("user32.dll")] static extern IntPtr MonitorFromWindow(IntPtr h, int flags);
        [DllImport("user32.dll")] static extern bool GetMonitorInfo(IntPtr m, ref MonitorInfo info);
        [StructLayout(LayoutKind.Sequential)] struct MonitorInfo { public int Size; public Rect32 Monitor, Work; public int Flags; }

        static Rect32 WorkArea(IntPtr window)
        {
            var info = new MonitorInfo { Size = Marshal.SizeOf(typeof(MonitorInfo)) };
            GetMonitorInfo(MonitorFromWindow(window, 2), ref info);
            return info.Work;
        }

        // ---------- содержимое ----------

        ContextMenu WhereMenu()
        {
            var m = new ContextMenu();
            var seen = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
            void Add(string path, string name = null)
            {
                if (string.IsNullOrEmpty(path) || !Directory.Exists(path) || !seen.Add(path.TrimEnd('\\'))) return;
                var item = Entry(name ?? Leaf(path), () => Open(path), null, Eq(path, Folder));
                var p = new StackPanel { Orientation = Orientation.Horizontal };
                p.Children.Add(new Image { Source = Item.IconFor(path, true, 16), Width = 16, Height = 16, Margin = new Thickness(0, 0, 6, 0) });
                p.Children.Add(new TextBlock { Text = name ?? Leaf(path) });
                item.Header = p;
                m.Items.Add(item);
            }
            for (var d = new DirectoryInfo(Folder); d != null; d = d.Parent) Add(d.FullName);
            m.Items.Add(new Separator());
            string F(Environment.SpecialFolder f) => Environment.GetFolderPath(f);
            var home = F(Environment.SpecialFolder.UserProfile);
            Add(F(Environment.SpecialFolder.DesktopDirectory), "Рабочий стол");
            Add(F(Environment.SpecialFolder.MyDocuments), "Документы");
            Add(Path.Combine(home, "Downloads"), "Загрузки");
            Add(F(Environment.SpecialFolder.MyPictures), "Изображения");
            Add(home);
            foreach (var f in settings.Favorites) Add(f);
            foreach (var d in DriveInfo.GetDrives()) if (d.IsReady) Add(d.Name, Volumes.Name(d.Name));
            return m;
        }

        static string Leaf(string path)
        {
            var n = Volumes.Name(path) ?? Path.GetFileName(path.TrimEnd('\\'));
            return n.Length > 0 ? n : path.TrimEnd('\\');
        }

        void PickerChrome()
        {
            var dir = TargetDir;
            var icon = Item.IconFor(dir, true, 16);
            PopupText(whereNav, icon, Leaf(dir));
            if (whereCompact != null) PopupText(whereCompact, icon, Leaf(dir));
            navButtons[0].IsEnabled = historyAt > 0;
            navButtons[1].IsEnabled = historyAt < history.Count - 1;
            foreach (var b in navButtons) b.Opacity = b.IsEnabled ? 1 : 0.5;
            for (int i = 0; i < pickViews.Count; i++) pickViews[i].Background = i == view ? Argb(255, 0xC9, 0xC9, 0xC9) : Brushes.White;
            PickerSelected();
        }

        /// <summary>Не даёт выбрать неподходящие файлы и несколько, когда просили один.</summary>
        bool PickerTrim(ListBox box, SelectionChangedEventArgs e)
        {
            var bad = box.SelectedItems.Cast<Item>().Where(i => !Selectable(i)).ToList();
            if (bad.Count == 0 && !pick.Multi && box.SelectedItems.Count > 1)
            {
                var last = e.AddedItems.Cast<object>().LastOrDefault() ?? box.SelectedItems[box.SelectedItems.Count - 1];
                bad = box.SelectedItems.Cast<Item>().Where(i => i != last).ToList();
            }
            if (bad.Count == 0) return false;
            foreach (var i in bad) box.SelectedItems.Remove(i); // вызовет это же событие ещё раз
            return true;
        }

        void PickerSelected()
        {
            if (pickOk == null) return;
            var sel = Selected();
            if (pick.Save)
            {
                // щелчок по файлу подставляет его имя
                if (sel.Count == 1 && !sel[0].IsDir && !sel[0].Path.Equals(clickedName) && NameField != null)
                {
                    clickedName = sel[0].Path;
                    NameField.Text = sel[0].Name;
                }
                pickOk.IsEnabled = NameField != null && NameField.Text.Trim().Length > 0;
                if (view == 2)
                {
                    PopupText(whereNav, Item.IconFor(TargetDir, true, 16), Leaf(TargetDir));
                    PopupText(whereCompact, Item.IconFor(TargetDir, true, 16), Leaf(TargetDir));
                }
            }
            else pickOk.IsEnabled = pick.Folders || sel.Count > 0;
        }

        string clickedName = "";

        void FocusNameField()
        {
            NameField.Focus();
            var stem = Path.GetFileNameWithoutExtension(NameField.Text).Length;
            NameField.Select(0, stem > 0 ? stem : NameField.Text.Length);
        }

        ContextMenu PickerContext()
        {
            var m = new ContextMenu();
            var sel = Selected();
            if (sel.Count > 0)
            {
                m.Items.Add(Entry(pick.Ok.Length > 0 ? pick.Ok : "Открыть", Accept));
                m.Items.Add(Entry("Быстрый просмотр", QuickLook, "Пробел"));
                m.Items.Add(Entry("Свойства", ShowInfo, "Ctrl+I"));
                m.Items.Add(Entry("Переименовать", BeginRename, "F2", false, sel.Count == 1));
            }
            else m.Items.Add(Entry("Новая папка", NewFolder, "Ctrl+Shift+N"));
            m.Items.Add(new Separator());
            m.Items.Add(Entry("Перейти к папке…", GoToFolder, "Ctrl+Shift+G"));
            m.Items.Add(Entry("Показывать скрытые файлы", () => { hidden = !hidden; Reload(); }, "Ctrl+Shift+.", hidden));
            return m;
        }

        bool PickerKey(Key key, bool ctrl, bool shift, bool alt)
        {
            var box = Keyboard.FocusedElement as TextBox;
            // переименование файла на месте обрабатывает само поле
            if (box != null && box != NameField && box != SearchBox) return false;
            if (key == Key.Escape && !(box == SearchBox && SearchBox.Text.Length > 0)) { Close(); return true; }
            if (ctrl && shift && key == Key.G) { Try(GoToFolder); return true; }
            if (ctrl && key == Key.L) { Try(GoToFolder); return true; }
            if (key == Key.Enter) { if (pickOk.IsEnabled) Accept(); return true; }
            if (box != null) return false;
            if (ctrl && key == Key.V)
            {
                // вставленный путь открывает его, как в окне Windows
                var text = Clipboard.ContainsText() ? Clipboard.GetText().Trim().Trim('"') : "";
                if (text.Length > 0) Try(() => Reveal(text));
                return true;
            }
            // удаление и перенос файлов в окне выбора отключены
            if (key == Key.Delete || (ctrl && (key == Key.Back || key == Key.X || key == Key.D || key == Key.N && !shift || key == Key.D4))) return true;
            if (ctrl && key == Key.W) { Close(); return true; }
            return false;
        }

        void Reveal(string path)
        {
            path = Environment.ExpandEnvironmentVariables(path);
            if (Directory.Exists(path)) { Open(path); return; }
            if (!File.Exists(path)) return;
            var full = Path.GetFullPath(path);
            Open(Path.GetDirectoryName(full));
            Loaded_.ContinueWith(_ => Select(new List<string> { full }), TaskScheduler.FromCurrentSynchronizationContext());
        }

        DragDropEffects PickerDragEffect(DragEventArgs e) => e.Data.GetDataPresent(DataFormats.FileDrop) ? DragDropEffects.Link : DragDropEffects.None;

        /// <summary>Как в macOS: брошенный в окно файл открывает свою папку и выделяется.</summary>
        void PickerDropped(DragEventArgs e)
        {
            e.Handled = true;
            if (e.Data.GetData(DataFormats.FileDrop) is string[] f && f.Length > 0) Try(() => Reveal(f[0]));
        }

        void GoToFolder()
        {
            var box = new TextBox { Text = "", FontSize = 13, Height = 22, Margin = new Thickness(0, 8, 0, 12), VerticalContentAlignment = VerticalAlignment.Center };
            var panel = new StackPanel { Margin = new Thickness(18) };
            panel.Children.Add(new TextBlock { Text = "Перейти к папке:", FontSize = 13 });
            panel.Children.Add(box);
            var d = Sheet(panel, 420);
            var row = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right };
            var cancel = MacButton("Отменить", 92);
            cancel.Click += (s, e) => d.Close();
            var go = MacButton("Перейти", 92, true);
            go.Margin = new Thickness(10, 0, 0, 0);
            cancel.IsCancel = go.IsDefault = true;
            go.Click += (s, e) => { d.DialogResult = true; };
            row.Children.Add(cancel);
            row.Children.Add(go);
            panel.Children.Add(row);
            d.Loaded += (s, e) => box.Focus();
            if (d.ShowDialog() == true) Reveal(box.Text.Trim().Trim('"'));
        }

        Window Sheet(FrameworkElement content, double width) => new Window
        {
            Owner = this, WindowStyle = WindowStyle.None, ResizeMode = ResizeMode.NoResize, ShowInTaskbar = false, Width = width,
            SizeToContent = SizeToContent.Height, WindowStartupLocation = WindowStartupLocation.CenterOwner, FontFamily = Assets.Font,
            Content = new Border { Child = content, Background = Argb(255, 0xEC, 0xEC, 0xEC), BorderBrush = Argb(255, 0xB0, 0xB0, 0xB0), BorderThickness = new Thickness(1) }
        };

        bool Confirm(string text, string yes)
        {
            var panel = new StackPanel { Margin = new Thickness(20) };
            panel.Children.Add(new TextBlock { Text = text, FontSize = 13, TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0, 0, 0, 16) });
            var d = Sheet(panel, 420);
            var row = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right };
            var replace = MacButton(yes, 92);
            replace.Click += (s, e) => { d.DialogResult = true; };
            var cancel = MacButton("Отменить", 92, true);
            cancel.Margin = new Thickness(10, 0, 0, 0);
            cancel.IsCancel = cancel.IsDefault = true;
            row.Children.Add(replace);
            row.Children.Add(cancel);
            panel.Children.Add(row);
            return d.ShowDialog() == true;
        }

        // ---------- ответ ----------

        void Accept()
        {
            try
            {
                var sel = Selected();
                if (pick.Folders)
                {
                    var dirs = sel.Where(i => i.IsDir).Select(i => i.Path).ToList();
                    if (dirs.Count == 0) dirs.Add(TargetDir);
                    Finish(dirs, Path.GetDirectoryName(dirs[0]) ?? dirs[0], Leaf(dirs[0]));
                }
                else if (pick.Save) AcceptSave();
                else
                {
                    if (sel.Count == 1 && sel[0].IsDir) { Open(sel[0].Path); return; }
                    var files = sel.Where(i => !i.IsDir).Select(i => i.Path).ToList();
                    if (files.Count > 0) Finish(files, Path.GetDirectoryName(files[0]), Path.GetFileName(files[0]));
                }
            }
            catch (Exception ex) { Alert.Show(this, ex.Message, "Не получилось"); }
        }

        void AcceptSave()
        {
            var name = NameField.Text.Trim();
            var sel = Selected();
            // выбрана папка и поле имени не в фокусе — заходим в неё
            if (!NameField.IsKeyboardFocused && sel.Count == 1 && sel[0].IsDir && view != 2) { Open(sel[0].Path); return; }
            if (name.Length == 0) return;
            var dir = view == 2 && sel.Count == 1 && sel[0].IsDir ? sel[0].Path : TargetDir;
            if (name.IndexOfAny(new[] { '\\', '/' }) >= 0)
            {
                var full = Path.GetFullPath(Path.Combine(dir, name));
                if (Directory.Exists(full)) { Open(full); NameField.Text = ""; return; }
                dir = Path.GetDirectoryName(full);
                name = Path.GetFileName(full);
                if (!Directory.Exists(dir)) { Alert.Show(this, "Такой папки нет: " + dir, "MacExplorer"); return; }
            }
            if (name.Length == 0 || name.IndexOfAny(Path.GetInvalidFileNameChars()) >= 0)
            {
                Alert.Show(this, "В имени файла нельзя использовать символы \\ / : * ? \" < > |", "MacExplorer");
                return;
            }
            if (!Path.HasExtension(name)) name += pick.Extension();
            var path = Path.Combine(dir, name);
            if (Directory.Exists(path)) { Open(path); NameField.Text = ""; return; }
            if (pick.Overwrite && File.Exists(path) && !Confirm("«" + name + "» уже существует. Вы хотите заменить его?", "Заменить")) return;
            if (saveTag >= 0)
            {
                var fresh = Settings.Load();
                fresh.Tags[path] = saveTag;
                fresh.Save();
            }
            Finish(new List<string> { path }, dir, name);
        }

        void Finish(List<string> paths, string folder, string name)
        {
            prefs.LastFolders[pick.ClientKey] = folder;
            pick.Answer(paths, folder, name);
            Close();
        }

        void PickerClosing()
        {
            if (!Compact) { prefs.Width = ActualWidth; prefs.Height = ActualHeight; }
            if (view < 3) prefs.View = view;
            prefs.Save();
            if (!pick.Answered) pick.Answer(null, "", "");
            // вернуть фокус окну программы, пока мы ещё на переднем плане
            if (pick.Owner != IntPtr.Zero && IsWindow(pick.Owner))
            {
                EnableWindow(pick.Owner, true);
                SetForegroundWindow(pick.Owner);
            }
        }

        // ---------- проверка на сборочной машине ----------

        async void AutoPick()
        {
            var auto = Environment.GetEnvironmentVariable("MACEXPLORER_PICK_AUTO");
            if (string.IsNullOrEmpty(auto)) return;
            try
            {
                var p = auto.Split('|'); // папка для снимков | имя | действие
                await Loaded_;
                await Task.Delay(900);
                if (p[1].Length > 0)
                {
                    if (pick.Save) NameField.Text = p[1];
                    else if (active != null)
                        foreach (var n in p[1].Split(';'))
                        {
                            var item = active.Items.Cast<Item>().FirstOrDefault(i => i.Name == n);
                            if (item != null) active.SelectedItems.Add(item);
                        }
                }
                await Task.Delay(500);
                SelfTest.Shot(this, Path.Combine(p[0], (pick.Save ? "save" : pick.Folders ? "folder" : pickOk.IsEnabled ? "open" : "open-disabled") + ".png"));
                if (pick.Save)
                {
                    ToggleExpanded();
                    await Task.Delay(900);
                    SelfTest.Shot(this, Path.Combine(p[0], "save-other.png"));
                }
                if (p.Length > 2 && p[2] == "cancel") Close(); else Accept();
                await Task.Delay(1500);
                if (IsVisible) Close();
            }
            catch (Exception ex) { File.AppendAllText(Path.Combine(auto.Split('|')[0], "picker-error.txt"), ex + "\n"); Close(); }
        }
    }
}
