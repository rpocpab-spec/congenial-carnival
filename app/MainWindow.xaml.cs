using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Data;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Threading;

namespace MacExplorer
{
    public partial class MainWindow : Window
    {
        public string Folder { get; private set; }
        public List<Item> Items { get; private set; } = new List<Item>();
        readonly List<string> history = new List<string>();
        int historyAt = -1;
        int view = 1;
        bool hidden;
        string sortKey = "Date";
        bool sortDesc = true;
        readonly HashSet<string> expanded = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
        GridViewColumn nameColumn;
        CancellationTokenSource loading;
        FileSystemWatcher watcher;
        readonly DispatcherTimer refresh = new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(400) };
        readonly DispatcherTimer searchDelay = new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(350) };
        readonly Settings settings = Settings.Load();
        ListBox active;
        Point dragStart;
        Item dragItem;
        bool collapseOnUp;

        public MainWindow(string start) : this(start, null) { }

        internal MainWindow(string start, PickRequest request)
        {
            pick = request;
            InitializeComponent();
            FontFamily = Assets.Font;
            view = settings.View;
            hidden = settings.Hidden;
            SideColumn.Width = new GridLength(settings.SidebarWidth);

            BtnClose.MouseLeftButtonUp += (s, e) => Close();
            BtnMin.MouseLeftButtonUp += (s, e) => Frost.Minimize(this);
            Frost.Attach(this, () => Translucent);
            BtnMax.MouseLeftButtonUp += (s, e) => WindowState = WindowState == WindowState.Maximized ? WindowState.Normal : WindowState.Maximized;
            StateChanged += (s, e) => Root.Margin = new Thickness(WindowState == WindowState.Maximized ? 7 : 0);

            BtnBack.Content = Glyphs.Make(Glyphs.Left, 6, 11, false, 1.8, "GoLeft", "NSGoLeftTemplate");
            BtnForward.Content = Glyphs.Make(Glyphs.Right, 6, 11, false, 1.8, "GoRight", "NSGoRightTemplate");
            View0.Content = Glyphs.Make(Glyphs.Grid, 14, 10, false, 1, "NSIconViewTemplate");
            View1.Content = Glyphs.Make(Glyphs.Lines, 13, 11, false, 1.2, "NSListViewTemplate");
            View2.Content = Glyphs.Make(Glyphs.ColumnsView, 16, 11, false, 1.1, "NSColumnViewTemplate");
            View3.Content = Glyphs.Make(Glyphs.Gallery, 14, 11.5, false, 1.1, "NSFlowViewTemplate");
            BtnSort.Content = Glyphs.WithChevron(Glyphs.Make(Glyphs.Arrange, 14, 14, false, 1, "ToolbarArrangeBy"));
            BtnAction.Content = Glyphs.WithChevron(Glyphs.Make(Glyphs.Gear, 13, 13, true, 0, "NSActionTemplate"));
            BtnShare.Content = Glyphs.Make(Glyphs.Share, 11, 15, false, 1.1, "NSShareTemplate");
            BtnTags.Content = Glyphs.Make(Glyphs.Tag, 17, 10, false, 1.1, "ToolbarTagIcon");
            Lights.MouseEnter += (s, e) => SignClose.Visibility = SignMin.Visibility = SignMax.Visibility = Visibility.Visible;
            Lights.MouseLeave += (s, e) => SignClose.Visibility = SignMin.Visibility = SignMax.Visibility = Visibility.Hidden;
            BtnBack.Click += (s, e) => Go(-1);
            BtnForward.Click += (s, e) => Go(1);
            var views = new[] { View0, View1, View2, View3 };
            for (int i = 0; i < 4; i++) { int n = i; views[i].Click += (s, e) => SetView(n); }
            BtnSort.Click += (s, e) => Popup(BtnSort, SortMenu());
            BtnAction.Click += (s, e) => Popup(BtnAction, ActionMenu());
            BtnShare.Click += (s, e) => Popup(BtnShare, ShareMenu());
            BtnTags.Click += (s, e) => Popup(BtnTags, TagMenu());
            SizeChanged += (s, e) => LayoutBar();
            Sidebar.SizeChanged += (s, e) => LayoutBar();
            ListMode.SizeChanged += (s, e) => FitName();
            Activated += (s, e) => SetActive(true);
            Deactivated += (s, e) =>
            {
                SetActive(false);
                if (Translucent) Dispatcher.BeginInvoke(new Action(() => Backdrop.KeepBackdrop(this)));
            };
            PathPanel.Visibility = settings.PathBar ? Visibility.Visible : Visibility.Collapsed;
            ListMode.Background = Stripes();

            BuildColumns();
            foreach (var box in new ListBox[] { ListMode, IconMode, Strip }) Wire(box);
            Sidebar.SelectionChanged += (s, e) =>
            {
                if (!syncing && Sidebar.SelectedItem is ListBoxItem li && li.Tag is string p && !Eq(p, Folder)) Open(p);
            };
            Sidebar.AllowDrop = true;
            BuildSidebar();

            SearchBox.TextChanged += (s, e) =>
            {
                SearchHint.Visibility = SearchBox.Text.Length == 0 ? Visibility.Visible : Visibility.Collapsed;
                searchDelay.Stop(); searchDelay.Start();
            };
            searchDelay.Tick += (s, e) => { searchDelay.Stop(); Reload(); };
            refresh.Tick += (s, e) =>
            {
                if (Items.Any(i => i.IsEditing) || Mouse.LeftButton == MouseButtonState.Pressed) return;
                refresh.Stop(); Reload();
            };
            PreviewKeyDown += OnKey;
            PreviewMouseDown += (s, e) =>
            {
                if (e.ChangedButton == MouseButton.XButton1) Go(-1);
                if (e.ChangedButton == MouseButton.XButton2) Go(1);
            };
            Closing += (s, e) =>
            {
                if (pick != null) { PickerClosing(); watcher?.Dispose(); return; }
                settings.View = view; settings.Hidden = hidden; settings.SidebarWidth = SideColumn.ActualWidth; settings.Save();
                watcher?.Dispose();
            };
            SourceInitialized += (s, e) =>
            {
                Backdrop.HideSystemButtons(this);
                Backdrop.ComposedFrame(this);
                if (pick == null) BuildNativeMenu(new System.Windows.Interop.WindowInteropHelper(this).Handle);
                Translucent = Backdrop.Apply(this);
                SetActive(true);
                if (pick != null) PickerPlace();
            };
            Loaded += (s, e) => { LayoutBar(); FitName(); };
            StateChanged += (s, e) => { if (pick == null && WindowState != WindowState.Minimized) SetTitleRow(WindowState != WindowState.Maximized && !full); };
            Deactivated += (s, e) => LeaveTop();
            Activated += (s, e) => { if (full) Cover(new System.Windows.Interop.WindowInteropHelper(this).Handle); };
            TopEdge.MouseEnter += (s, e) => SetTitleRow(true);
            PreviewMouseMove += (s, e) => { if (pick == null && (WindowState == WindowState.Maximized || full) && titleRow && e.GetPosition(this).Y > 62) SetTitleRow(false); };
            if (pick != null) SetupPicker();
            Open(start);
        }

        public bool Translucent { get; private set; }

        bool titleRow = true;

        // Как в Catalina: в полном экране строка заголовка с кнопками окна скрыта, панель инструментов поднимается наверх.
        internal void SetTitleRow(bool show)
        {
            titleRow = show;
            Toolbar.Height = show ? 54 : 34;
            Lights.Visibility = TitlePanel.Visibility = show ? Visibility.Visible : Visibility.Collapsed;
            TopEdge.Visibility = show ? Visibility.Collapsed : Visibility.Visible;
            foreach (FrameworkElement el in new FrameworkElement[] { BtnBack, BtnForward, Tools, SearchPanel }) Canvas.SetTop(el, show ? 25 : 6);
            var chrome = System.Windows.Shell.WindowChrome.GetWindowChrome(this);
            if (chrome != null && !chrome.IsFrozen) chrome.CaptionHeight = show ? 54 : 34;
            if (show) LayoutBar();
        }

        static Brush Argb(byte a, byte r, byte g, byte b) => new SolidColorBrush(Color.FromArgb(a, r, g, b));

        // Значения материалов Catalina: боковая панель #F6F6F6, просвечивает и в неактивном окне; заголовок почти непрозрачен.
        void SetActive(bool on)
        {
            Sidebar.Background = Translucent ? Argb(0x9E, 0xDD, 0xDE, 0xE2) : Argb(255, 0xDE, 0xDF, 0xE3);
            byte alpha = (byte)(Translucent ? 0xF2 : 0xFF);
            Brush bar = !on ? new SolidColorBrush(Color.FromArgb(alpha, 0xF6, 0xF6, 0xF6))
                : (Brush)new LinearGradientBrush(Color.FromArgb(alpha, 0xE7, 0xE7, 0xE7), Color.FromArgb(alpha, 0xD3, 0xD3, 0xD3), 90);
            Toolbar.Background = bar;
            StatusPanel.Background = bar;
            BtnClose.Fill = on ? Argb(255, 0xFF, 0x5F, 0x57) : Argb(255, 0xDC, 0xDC, 0xDC);
            BtnMin.Fill = on ? Argb(255, 0xFE, 0xBC, 0x2E) : Argb(255, 0xDC, 0xDC, 0xDC);
            BtnMax.Fill = on ? Argb(255, 0x28, 0xC8, 0x40) : Argb(255, 0xDC, 0xDC, 0xDC);
            TitlePanel.Opacity = on ? 1 : 0.45;
            Tools.Opacity = on ? 1 : 0.6;
            Resources["Sel"] = on ? Argb(255, 0x21, 0x65, 0xDA) : Argb(255, 0xDC, 0xDC, 0xDC);
            Resources["SelLine"] = on ? Argb(255, 0x5C, 0x8F, 0xE4) : Argb(255, 0xDC, 0xDC, 0xDC);
            Resources["SelText"] = on ? Brushes.White : Brushes.Black;
        }

        static Brush Stripes()
        {
            var g = new DrawingGroup();
            g.Children.Add(new GeometryDrawing(Brushes.White, null, new RectangleGeometry(new Rect(0, 0, 10, 19))));
            g.Children.Add(new GeometryDrawing(Argb(255, 0xF5, 0xF5, 0xF7), null, new RectangleGeometry(new Rect(0, 19, 10, 19))));
            return new DrawingBrush(g) { TileMode = TileMode.Tile, ViewportUnits = BrushMappingMode.Absolute, Viewport = new Rect(0, 25, 10, 38), Stretch = Stretch.None, AlignmentX = AlignmentX.Left, AlignmentY = AlignmentY.Top };
        }

        void LayoutBar()
        {
            double width = Bar.ActualWidth;
            if (width <= 0) return;
            TopEdge.Width = width;
            double side = Sidebar.ActualWidth;
            double toolsLeft = Math.Max(68, side + 4.5);
            const double toolsWidth = 110 + 54 + 54 + 46 + 46;
            toolsLeft = Math.Max(68, Math.Min(toolsLeft, width - toolsWidth - 120));
            Canvas.SetLeft(Tools, toolsLeft);
            double search = Math.Max(90, Math.Min(323, width - 8 - (toolsLeft + toolsWidth + 8)));
            SearchPanel.Width = search;
            Canvas.SetLeft(SearchPanel, width - 8 - search);
            TitlePanel.Measure(new Size(width, 20));
            Canvas.SetLeft(TitlePanel, Math.Max(68, (width - TitlePanel.DesiredSize.Width) / 2));
        }

        void FitName()
        {
            if (nameColumn == null || ListMode.ActualWidth <= 0) return;
            var others = ((GridView)ListMode.View).Columns.Where(x => x != nameColumn).Sum(x => x.ActualWidth > 0 ? x.ActualWidth : x.Width);
            var scroll = ListMode.Items.Count * 19 + 25 > ListMode.ActualHeight ? 11 : 0;
            nameColumn.Width = Math.Max(200, ListMode.ActualWidth - others - scroll - 3);
        }

        static bool Eq(string a, string b) => string.Equals(a, b, StringComparison.OrdinalIgnoreCase);

        static void Popup(FrameworkElement at, ContextMenu m)
        {
            m.PlacementTarget = at;
            m.Placement = PlacementMode.Bottom;
            m.IsOpen = true;
        }

        static MenuItem Entry(string title, Action act, string keys = null, bool check = false, bool enabled = true)
        {
            var m = new MenuItem { Header = title, InputGestureText = keys, IsChecked = check, IsEnabled = enabled };
            m.Click += (s, e) => Try(act);
            return m;
        }

        static void Try(Action a)
        {
            try { a(); }
            catch (Exception ex) { Alert.Show(null, ex.Message, "Не получилось"); }
        }

        // ---------- навигация и загрузка ----------

        public void Open(string path, bool remember = true)
        {
            if (path != Bin.Path)
            {
                if (!Directory.Exists(path)) return;
                path = System.IO.Path.GetFullPath(path);
            }
            if (remember)
            {
                history.RemoveRange(historyAt + 1, history.Count - historyAt - 1);
                history.Add(path);
                historyAt = history.Count - 1;
            }
            Folder = path;
            SearchBox.Text = "";
            searchDelay.Stop();
            Items = new List<Item>();
            Columns.Children.Clear();
            Watch(path);
            Reload();
        }

        void Go(int step)
        {
            int n = historyAt + step;
            if (n < 0 || n >= history.Count) return;
            historyAt = n;
            Open(history[n], false);
        }

        void Up()
        {
            if (InTrash) return;
            var p = Directory.GetParent(Folder);
            if (p != null) Open(p.FullName);
        }

        void Watch(string path)
        {
            watcher?.Dispose();
            watcher = null;
            if (path == Bin.Path) return;
            try
            {
                watcher = new FileSystemWatcher(path) { NotifyFilter = NotifyFilters.FileName | NotifyFilters.DirectoryName | NotifyFilters.LastWrite | NotifyFilters.Size };
                FileSystemEventHandler h = (s, e) => Dispatcher.BeginInvoke((Action)(() => { refresh.Stop(); refresh.Start(); }));
                watcher.Created += h; watcher.Deleted += h; watcher.Changed += h;
                watcher.Renamed += (s, e) => h(s, e);
                watcher.EnableRaisingEvents = true;
            }
            catch { }
        }

        public Task Loaded_ { get; private set; } = Task.CompletedTask;
        public void Reload() => Loaded_ = ReloadAsync();

        async Task ReloadAsync()
        {
            loading?.Cancel();
            var cts = loading = new CancellationTokenSource();
            var dir = Folder;
            var query = SearchBox.Text.Trim();
            var keep = Selected().Select(i => i.Path).ToList();
            UpdateChrome();
            List<Item> result;
            try
            {
                if (query.Length > 0) Status.Text = "Поиск…";
                result = await Task.Run(() => dir == Bin.Path ? Bin.List(query) : query.Length > 0 ? Item.Search(dir, query, hidden, cts.Token) : Item.List(dir, hidden));
            }
            catch (Exception ex)
            {
                if (cts == loading) { Show(new List<Item>()); Status.Text = ex.Message; }
                return;
            }
            if (cts != loading) return;
            Show(Sort(result));
            Select(keep);
        }

        List<Item> Sort(IEnumerable<Item> src)
        {
            var cmp = StringComparer.CurrentCultureIgnoreCase;
            IOrderedEnumerable<Item> o;
            switch (sortKey)
            {
                case "Date": o = src.OrderBy(i => i.Modified); break;
                case "Size": o = src.OrderBy(i => i.Size); break;
                case "Kind": o = src.OrderBy(i => i.Kind, cmp); break;
                default: o = src.OrderBy(i => i.Name, cmp); break;
            }
            var list = o.ThenBy(i => i.Name, cmp).ToList();
            if (sortDesc) list.Reverse();
            return list;
        }

        void SortBy(string key)
        {
            sortDesc = sortKey == key && !sortDesc;
            sortKey = key;
            MarkSort();
            var keep = Selected().Select(i => i.Path).ToList();
            Show(Sort(Items));
            Select(keep);
        }

        void Decorate(Item i, int depth)
        {
            i.Depth = depth;
            i.IsExpanded = i.IsDir && expanded.Contains(i.Path) && SearchBox.Text.Length == 0;
            i.Tag = settings.Tags.TryGetValue(i.Path, out var t) ? t : -1;
            if (cutPaths.Contains(i.Path) || i.IsHidden) i.Dim = 0.66;
            if (pick != null) i.Dim = !Selectable(i) && !i.IsDir ? 0.35 : i.IsHidden ? 0.66 : 1;
        }

        List<Item> Flatten(List<Item> items, int depth)
        {
            var list = new List<Item>();
            foreach (var i in items)
            {
                Decorate(i, depth);
                list.Add(i);
                if (!i.IsExpanded || depth > 20) continue;
                try { list.AddRange(Flatten(Sort(Item.List(i.Path, hidden)), depth + 1)); }
                catch { }
            }
            return list;
        }

        internal void ToggleFolder(Item item)
        {
            if (!item.IsDir || view != 1 || InTrash || SearchBox.Text.Length > 0) return;
            if (!expanded.Remove(item.Path)) expanded.Add(item.Path);
            var keep = Selected().Select(i => i.Path).ToList();
            var scroll = FindChild<ScrollViewer>(ListMode);
            var offset = scroll?.VerticalOffset ?? 0;
            Show(Items);
            Select(keep);
            scroll?.ScrollToVerticalOffset(offset);
        }

        static T FindChild<T>(DependencyObject d) where T : DependencyObject
        {
            for (int i = 0; i < VisualTreeHelper.GetChildrenCount(d); i++)
            {
                var c = VisualTreeHelper.GetChild(d, i);
                if (c is T t) return t;
                var deeper = FindChild<T>(c);
                if (deeper != null) return deeper;
            }
            return null;
        }

        readonly HashSet<string> cutPaths = new HashSet<string>(StringComparer.OrdinalIgnoreCase);

        ListBox Primary => view == 0 ? IconMode : view == 3 ? Strip : ListMode;

        void Show(List<Item> items)
        {
            Items = items;
            foreach (var i in items) Decorate(i, 0);
            ListMode.ItemsSource = view == 1 ? Flatten(items, 0) : null;
            IconMode.ItemsSource = view == 0 ? items : null;
            Strip.ItemsSource = view == 3 ? items : null;
            ListMode.Visibility = view == 1 ? Visibility.Visible : Visibility.Collapsed;
            IconMode.Visibility = view == 0 ? Visibility.Visible : Visibility.Collapsed;
            ColumnMode.Visibility = view == 2 ? Visibility.Visible : Visibility.Collapsed;
            GalleryMode.Visibility = view == 3 ? Visibility.Visible : Visibility.Collapsed;
            if (view == 2) ShowRootColumn();
            else active = Primary;
            FitName();
            if (view == 3) { GalleryImage.Source = null; GalleryName.Text = ""; if (items.Count > 0) Strip.SelectedIndex = 0; }
            UpdateStatus();
        }

        /// <summary>Выделяет файл, когда папка прочитается.</summary>
        internal void ShowFile(string path) =>
            Loaded_.ContinueWith(_ => Select(new List<string> { path }), TaskScheduler.FromCurrentSynchronizationContext());

        void Select(List<string> paths)
        {
            if (active == null || paths.Count == 0) return;
            var set = new HashSet<string>(paths, StringComparer.OrdinalIgnoreCase);
            var found = active.Items.Cast<Item>().Where(i => set.Contains(i.Path)).ToList();
            if (found.Count == 0) return;
            active.SelectedItems.Clear();
            foreach (var i in found) active.SelectedItems.Add(i);
            active.ScrollIntoView(found[0]);
        }

        public int CurrentView => view;

        public void SetView(int n)
        {
            var keep = Selected().Select(i => i.Path).ToList();
            view = n;
            Show(Items);
            Select(keep);
            UpdateChrome();
        }

        void UpdateChrome()
        {
            RefreshMenu();
            if (pick != null) PickerChrome();
            var name = InTrash ? "Корзина" : Volumes.Name(Folder) ?? System.IO.Path.GetFileName(Folder.TrimEnd('\\'));
            if (name.Length == 0) name = Folder;
            Title = TitleText.Text = name;
            TitleIcon.Source = InTrash ? Assets.Find("TrashIcon", 16) ?? Assets.Icon("GenericFolderIcon", "folder", 16) : Item.IconFor(Folder, true, 16);
            TrashChrome();
            LayoutBar();
            SyncSidebar();
            BtnBack.IsEnabled = historyAt > 0;
            BtnForward.IsEnabled = historyAt < history.Count - 1;
            var views = new[] { View0, View1, View2, View3 };
            for (int i = 0; i < 4; i++) views[i].Tag = i == view ? "on" : "";

            PathBar.Children.Clear();
            var chain = new List<DirectoryInfo>();
            for (var d = InTrash ? null : new DirectoryInfo(Folder); d != null; d = d.Parent) chain.Insert(0, d);
            foreach (var d in chain)
            {
                if (PathBar.Children.Count > 0) PathBar.Children.Add(new TextBlock { Text = "  ▸  ", FontSize = 8, Foreground = Brushes.Gray, VerticalAlignment = VerticalAlignment.Center });
                var p = new StackPanel { Orientation = Orientation.Horizontal, Background = Brushes.Transparent };
                p.Children.Add(new Image { Source = Item.IconFor(d.FullName, true, 14), Width = 14, Height = 14, Margin = new Thickness(0, 0, 3, 0) });
                p.Children.Add(new TextBlock { Text = Volumes.Name(d.FullName) ?? d.Name, FontSize = 11, VerticalAlignment = VerticalAlignment.Center });
                var full = d.FullName;
                p.MouseLeftButtonUp += (s, e) => Open(full);
                PathBar.Children.Add(p);
            }
        }

        void UpdateStatus()
        {
            int sel = Selected().Count;
            int total = view == 2 && active != null ? active.Items.Count : Items.Count;
            var free = "";
            if (emptyButton != null) emptyButton.IsEnabled = Items.Count > 0;
            if (!InTrash)
            try
            {
                var root = System.IO.Path.GetPathRoot(Folder);
                if (!root.StartsWith("\\\\")) free = ", доступно " + Item.FormatSize(new DriveInfo(root).AvailableFreeSpace);
            }
            catch { }
            Status.Text = (sel > 0 ? "Выбрано " + sel + " из " + total : "Объектов: " + total) + free;
        }

        public List<Item> Selected() => active == null ? new List<Item>() : active.SelectedItems.Cast<Item>().ToList();

        /// <summary>Папка, в которую вставлять и где создавать.</summary>
        string TargetDir => view == 2 && active?.Tag is string s ? s : Folder;

        // ---------- список и колонки ----------

        void BuildColumns()
        {
            var g = new GridView { ColumnHeaderContainerStyle = (Style)FindResource("Header") };
            GridViewColumn Col(string key, double width, string path, DataTemplate tpl = null, bool right = false)
            {
                var col = new GridViewColumn { Header = new GridViewColumnHeader { Tag = key, Style = (Style)FindResource("Header") }, Width = width };
                if (tpl != null) col.CellTemplate = tpl;
                else
                {
                    var f = new FrameworkElementFactory(typeof(TextBlock));
                    f.SetBinding(TextBlock.TextProperty, new Binding(path));
                    f.SetValue(TextBlock.OpacityProperty, 0.62);
                    f.SetValue(TextBlock.MarginProperty, new Thickness(3, 0, 0, 0));
                    f.SetValue(TextBlock.TextTrimmingProperty, TextTrimming.CharacterEllipsis);
                    if (right)
                    {
                        f.SetValue(TextBlock.TextAlignmentProperty, TextAlignment.Right);
                        f.SetValue(FrameworkElement.WidthProperty, width - 27);
                        f.SetValue(FrameworkElement.HorizontalAlignmentProperty, HorizontalAlignment.Left);
                    }
                    col.CellTemplate = new DataTemplate { VisualTree = f };
                }
                g.Columns.Add(col);
                return col;
            }
            nameColumn = Col("Name", 341, null, (DataTemplate)FindResource("NameCell"));
            Col("Date", 179, "DateText");
            Col("Size", 97, "SizeText", null, true);
            Col("Kind", 116, "Kind");
            ListMode.View = g;
            MarkSort();
            ListMode.AddHandler(ButtonBase.ClickEvent, new RoutedEventHandler((s, e) =>
            {
                if (e.OriginalSource is GridViewColumnHeader h && h.Tag is string key) SortBy(key);
            }));
        }

        void MarkSort()
        {
            var titles = new Dictionary<string, string> { { "Name", "Имя" }, { "Date", "Дата изменения" }, { "Size", "Размер" }, { "Kind", "Тип" } };
            foreach (var col in ((GridView)ListMode.View).Columns)
            {
                var h = (GridViewColumnHeader)col.Header;
                var key = (string)h.Tag;
                var p = new DockPanel();
                if (key == sortKey)
                {
                    var mark = new System.Windows.Shapes.Path
                    {
                        Data = Geometry.Parse(sortDesc ? Glyphs.Down : "M0.5,4 L4,0.5 L7.5,4"), Stroke = Brushes.DimGray, StrokeThickness = 1.2,
                        VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(0, 0, 3, 0)
                    };
                    DockPanel.SetDock(mark, Dock.Right);
                    p.Children.Add(mark);
                }
                p.Children.Add(new TextBlock { Text = titles[key], FontWeight = key == sortKey ? FontWeights.SemiBold : FontWeights.Normal });
                h.Content = p;
            }
        }

        ListBox MakeColumn(string dir, List<Item> items)
        {
            if (pick != null) foreach (var i in items) Decorate(i, 0);
            var box = new ListBox
            {
                Width = 220, BorderThickness = new Thickness(0, 0, 1, 0), SelectionMode = SelectionMode.Extended,
                ItemContainerStyle = (Style)FindResource("Row"), ItemTemplate = (DataTemplate)FindResource("ColumnCell"),
                ItemsSource = items, Tag = dir
            };
            ScrollViewer.SetHorizontalScrollBarVisibility(box, ScrollBarVisibility.Disabled);
            Wire(box);
            Columns.Children.Add(box);
            return box;
        }

        void ShowRootColumn()
        {
            Columns.Children.Clear();
            active = MakeColumn(Folder, Items);
        }

        void ColumnPicked(ListBox box)
        {
            int at = Columns.Children.IndexOf(box);
            if (at < 0) return;
            while (Columns.Children.Count > at + 1) Columns.Children.RemoveAt(at + 1);
            if (box.SelectedItems.Count != 1) return;
            var item = (Item)box.SelectedItem;
            if (item.IsDir)
            {
                try { MakeColumn(item.Path, Sort(Item.List(item.Path, hidden))); }
                catch { }
            }
            else
            {
                var p = new StackPanel { Width = 240, Margin = new Thickness(12) };
                p.Children.Add(new Image { Source = Item.IsImage(item.Path) ? Item.LoadImage(item.Path, 440) ?? item.Icon : item.Icon, MaxHeight = 160 });
                p.Children.Add(new TextBlock { Text = item.Name, FontSize = 13, TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0, 8, 0, 4) });
                p.Children.Add(new TextBlock { Text = item.Kind + " — " + item.SizeText + "\nИзменён: " + item.DateText, Foreground = Brushes.Gray, FontSize = 11 });
                Columns.Children.Add(p);
            }
            Dispatcher.BeginInvoke((Action)(() => ColumnMode.ScrollToRightEnd()), DispatcherPriority.Background);
        }

        public void SelectIndex(int i)
        {
            if (active != null && i < active.Items.Count) active.SelectedIndex = i;
        }

        // ---------- мышь ----------

        static Item ItemAt(object source)
        {
            var d = source as DependencyObject;
            while (d != null)
            {
                if (d is ListBoxItem li) return li.DataContext as Item;
                d = d is Visual ? VisualTreeHelper.GetParent(d) : LogicalTreeHelper.GetParent(d);
            }
            return null;
        }

        static bool IsDisclosure(object source)
        {
            var d = source as DependencyObject;
            while (d is Visual && !(d is ListBoxItem))
            {
                if (d is FrameworkElement f && f.Tag as string == "disclosure") return true;
                d = VisualTreeHelper.GetParent(d);
            }
            return false;
        }

        static bool InChrome(object source)
        {
            var d = source as DependencyObject;
            while (d != null && !(d is ListBox && !(d is null)))
            {
                if (d is ScrollBar || d is GridViewColumnHeader || d is TextBox) return true;
                d = d is Visual ? VisualTreeHelper.GetParent(d) : LogicalTreeHelper.GetParent(d);
            }
            return false;
        }

        void Wire(ListBox box)
        {
            box.AllowDrop = true;
            box.GotKeyboardFocus += (s, e) => { active = box; };
            box.SelectionChanged += (s, e) =>
            {
                if (pick != null && PickerTrim(box, e)) return;
                if (box.SelectedItems.Count > 0 || box == active) active = box;
                if (view == 2) ColumnPicked(box);
                if (view == 3 && box.SelectedItem is Item i)
                {
                    GalleryImage.Source = Item.IsImage(i.Path) ? Item.LoadImage(i.Path, 1200) ?? i.Icon : i.Icon;
                    GalleryName.Text = i.Name;
                }
                UpdateStatus();
                if (pick != null) PickerSelected();
            };
            box.MouseDoubleClick += (s, e) =>
            {
                if (e.ChangedButton == MouseButton.Left && !InChrome(e.OriginalSource) && !IsDisclosure(e.OriginalSource) && ItemAt(e.OriginalSource) != null) OpenSelected();
            };
            box.PreviewMouseLeftButtonDown += (s, e) =>
            {
                dragItem = null; collapseOnUp = false;
                if (InChrome(e.OriginalSource)) return;
                var item = ItemAt(e.OriginalSource);
                if (item != null && item.IsDir && IsDisclosure(e.OriginalSource)) { e.Handled = true; ToggleFolder(item); return; }
                active = box;
                if (item == null) { box.UnselectAll(); box.Focus(); return; }
                dragStart = e.GetPosition(this);
                dragItem = item;
                // не сбрасывать выделение нескольких файлов до начала перетаскивания
                if (e.ClickCount == 1 && Keyboard.Modifiers == ModifierKeys.None && box.SelectedItems.Count > 1 && box.SelectedItems.Contains(item))
                {
                    collapseOnUp = true; e.Handled = true; box.Focus();
                }
            };
            box.PreviewMouseLeftButtonUp += (s, e) =>
            {
                if (collapseOnUp && dragItem != null) { box.UnselectAll(); box.SelectedItem = dragItem; }
                dragItem = null; collapseOnUp = false;
            };
            box.PreviewMouseMove += (s, e) =>
            {
                if (dragItem == null || e.LeftButton != MouseButtonState.Pressed) return;
                var d = e.GetPosition(this) - dragStart;
                if (Math.Abs(d.X) < SystemParameters.MinimumHorizontalDragDistance && Math.Abs(d.Y) < SystemParameters.MinimumVerticalDragDistance) return;
                var paths = box.SelectedItems.Cast<Item>().Select(i => i.Path).ToArray();
                dragItem = null; collapseOnUp = false;
                if (paths.Length > 0 && pick == null && !InTrash) DragDrop.DoDragDrop(box, new DataObject(DataFormats.FileDrop, paths), DragDropEffects.Copy | DragDropEffects.Move);
            };
            box.DragOver += (s, e) => { e.Effects = pick != null ? PickerDragEffect(e) : Effect(e, DropDir(box, e)); e.Handled = true; };
            box.Drop += (s, e) => { if (pick != null) PickerDropped(e); else Drop_(e, DropDir(box, e)); };
            box.PreviewMouseRightButtonDown += (s, e) =>
            {
                active = box;
                var item = ItemAt(e.OriginalSource);
                if (item == null) box.UnselectAll();
                else if (!box.SelectedItems.Contains(item)) { box.UnselectAll(); box.SelectedItem = item; }
                box.Focus();
            };
            box.ContextMenuOpening += (s, e) => { e.Handled = true; if (!InChrome(e.OriginalSource)) Popup2(pick != null ? PickerContext() : ContextFor()); };
        }

        static void Popup2(ContextMenu m) { m.Placement = PlacementMode.MousePoint; m.IsOpen = true; }

        string DropDir(ListBox box, DragEventArgs e)
        {
            var i = ItemAt(e.OriginalSource);
            return i != null && i.IsDir ? i.Path : box.Tag as string ?? Folder;
        }

        static DragDropEffects Effect(DragEventArgs e, string dir)
        {
            if (dir == Bin.Path) return DragDropEffects.Move;
            if (!(e.Data.GetData(DataFormats.FileDrop) is string[] f) || f.Length == 0) return DragDropEffects.None;
            if ((e.KeyStates & DragDropKeyStates.ControlKey) != 0) return DragDropEffects.Copy;
            if ((e.KeyStates & DragDropKeyStates.ShiftKey) != 0) return DragDropEffects.Move;
            return Eq(System.IO.Path.GetPathRoot(f[0]), System.IO.Path.GetPathRoot(dir)) ? DragDropEffects.Move : DragDropEffects.Copy;
        }

        void Drop_(DragEventArgs e, string dir)
        {
            e.Handled = true;
            var fx = Effect(e, dir);
            if (fx == DragDropEffects.None) return;
            if (!(e.Data.GetData(DataFormats.FileDrop) is string[] files)) return;
            if (dir == Bin.Path)
            {
                // перетащили в окно корзины — значит, в корзину
                if (!InTrash || files.Any(x => x.IndexOf("$Recycle.Bin", StringComparison.OrdinalIgnoreCase) >= 0)) return;
                Try(() => { FileOps.Trash(files); Reload(); });
                return;
            }
            if (files.Any(f => Eq(f, dir))) return;
            Try(() => FileOps.Transfer(files, dir, fx == DragDropEffects.Move));
            e.Effects = DragDropEffects.None; // файлы уже перемещены нами
            Reload();
        }

        // ---------- команды ----------

        void OpenSelected()
        {
            if (pick != null) { Accept(); return; }
            var sel = Selected();
            if (sel.Count == 0) return;
            if (InTrash) { Alert.Show(this, "Объект нельзя открыть, пока он в Корзине. Сначала выберите «Положить на место».", "Корзина"); return; }
            if (sel.Count == 1 && sel[0].IsDir) { Open(sel[0].Path); return; }
            foreach (var i in sel.Where(i => !i.IsDir && i.Ext == "zip")) Unzip(i.Path);
            foreach (var i in sel.Where(i => !i.IsDir && i.Ext != "zip"))
                Try(() => Process.Start(new ProcessStartInfo(i.Path) { UseShellExecute = true, WorkingDirectory = System.IO.Path.GetDirectoryName(i.Path) }));
        }

        /// <summary>Двойной щелчок по zip распаковывает его, как «Утилита архивирования».</summary>
        internal async void Unzip(string zip)
        {
            var status = Status.Text;
            Status.Text = "Распаковка «" + System.IO.Path.GetFileName(zip) + "»…";
            Cursor = Cursors.AppStarting;
            try
            {
                var made = await Task.Run(() => FileOps.Unzip(zip));
                if (Eq(Folder.TrimEnd('\\'), System.IO.Path.GetDirectoryName(made).TrimEnd('\\')) || view == 2 || view == 1)
                {
                    Reload();
                    await Loaded_;
                    Select(new List<string> { made });
                }
                else Status.Text = status;
            }
            catch (InvalidDataException)
            {
                // архив с паролем или неизвестным сжатием — пусть открывает проводник Windows
                Process.Start("explorer.exe", "\"" + zip + "\"");
                Status.Text = status;
            }
            catch (Exception ex) { Status.Text = status; Alert.Show(this, ex.Message, "Не получилось распаковать"); }
            finally { Cursor = null; }
        }

        internal void BeginRename()
        {
            var sel = Selected();
            if (sel.Count != 1 || view == 3 || InTrash) return;
            active.ScrollIntoView(sel[0]);
            sel[0].EditName = sel[0].Name;
            sel[0].IsEditing = true;
        }

        void EndRename(Item item, bool apply)
        {
            if (!item.IsEditing) return;
            item.IsEditing = false;
            if (!apply) return;
            Try(() =>
            {
                var dst = FileOps.Rename(item.Path, item.EditName);
                if (dst != item.Path)
                {
                    if (settings.Tags.TryGetValue(item.Path, out var t)) { settings.Tags.Remove(item.Path); settings.Tags[dst] = t; settings.Save(); }
                }
                if (dst != item.Path) { Reload(); Loaded_.ContinueWith(_ => Select(new List<string> { dst }), TaskScheduler.FromCurrentSynchronizationContext()); }
            });
        }

        void NameBox_Loaded(object sender, RoutedEventArgs e)
        {
            var t = (TextBox)sender;
            t.IsVisibleChanged -= NameBox_Visible;
            t.IsVisibleChanged += NameBox_Visible;
            if (t.IsVisible) FocusName(t);
        }

        void NameBox_Visible(object sender, DependencyPropertyChangedEventArgs e)
        {
            if ((bool)e.NewValue) FocusName((TextBox)sender);
        }

        void FocusName(TextBox t)
        {
            if (!(t.DataContext is Item i)) return;
            Dispatcher.BeginInvoke((Action)(() =>
            {
                t.Focus();
                var stem = i.IsDir ? t.Text.Length : System.IO.Path.GetFileNameWithoutExtension(t.Text).Length;
                t.Select(0, stem > 0 ? stem : t.Text.Length);
            }), DispatcherPriority.Input);
        }

        void NameBox_KeyDown(object sender, KeyEventArgs e)
        {
            var i = (Item)((TextBox)sender).DataContext;
            if (e.Key == Key.Enter || e.Key == Key.Escape) { EndRename(i, e.Key == Key.Enter); active?.Focus(); e.Handled = true; }
        }

        void NameBox_LostFocus(object sender, KeyboardFocusChangedEventArgs e)
        {
            if (((TextBox)sender).DataContext is Item i) EndRename(i, true);
        }

        void NewFolder()
        {
            if (InTrash) return;
            var path = FileOps.NewFolder(TargetDir);
            Reload();
            Loaded_.ContinueWith(_ => { Select(new List<string> { path }); BeginRename(); }, TaskScheduler.FromCurrentSynchronizationContext());
        }

        void Copy(bool cut)
        {
            if (InTrash) return;
            var sel = Selected();
            FileOps.ToClipboard(sel.Select(i => i.Path), cut);
            cutPaths.Clear();
            foreach (var i in Items) i.Dim = i.IsHidden ? 0.66 : 1;
            foreach (var i in sel) { i.Dim = cut ? 0.66 : 1; if (cut) cutPaths.Add(i.Path); }
        }

        void ToggleDefault()
        {
            try
            {
                if (DefaultManager.Enabled)
                {
                    DefaultManager.Disable();
                    Alert.Show(this, "Папки, диски и Win+E снова открываются в проводнике Windows.", "MacExplorer");
                }
                else
                {
                    DefaultManager.Enable();
                    Alert.Show(this, "Теперь папки, диски и Win+E открываются здесь.\n\nПрежде чем удалять программу, снимите эту галочку.", "MacExplorer");
                }
            }
            catch (Exception ex) { Alert.Show(this, ex.Message, "Ошибка"); }
        }

        void ToggleDialogs()
        {
            try
            {
                if (FileDialogs.Enabled)
                {
                    FileDialogs.Disable();
                    Alert.Show(this, "Программы снова открывают обычные окна Windows.", "MacExplorer");
                }
                else
                {
                    FileDialogs.Enable();
                    Alert.Show(this, "Окна «Открыть» и «Сохранить» теперь в стиле Catalina.\n\nУже запущенные программы перезапустите. Если зажать Shift в момент открытия, появится обычное окно Windows.", "MacExplorer");
                }
            }
            catch (Exception ex) { Alert.Show(this, ex.Message, "Ошибка"); }
        }

        void ToggleCorners()
        {
            try
            {
                if (Corners.Enabled)
                {
                    Corners.Disable();
                    Alert.Show(this, "Окна снова скругляются так, как в Windows.", "MacExplorer");
                }
                else
                {
                    Corners.Enable();
                    Alert.Show(this, "Окна всех программ получают малое скругление, как в Catalina. Это будет включаться вместе с Windows.\n\nНекоторые окна (например, программ от имени администратора) могут остаться прежними.", "MacExplorer");
                }
            }
            catch (Exception ex) { Alert.Show(this, ex.Message, "Ошибка"); }
        }

        void ToggleShadows()
        {
            try
            {
                if (WindowShadows.Enabled)
                {
                    WindowShadows.Disable();
                    Alert.Show(this, "Тени окон снова как в Windows.", "MacExplorer");
                }
                else
                {
                    WindowShadows.Enable();
                    Alert.Show(this, "Окна всех программ получают мягкую тень, как в Catalina. Это будет включаться вместе с Windows.", "MacExplorer");
                }
            }
            catch (Exception ex) { Alert.Show(this, ex.Message, "Ошибка"); }
        }

        void TogglePathBar()
        {
            settings.PathBar = !settings.PathBar;
            PathPanel.Visibility = settings.PathBar ? Visibility.Visible : Visibility.Collapsed;
            settings.Save();
        }

        static readonly (string Name, string Color)[] TagColors =
        {
            ("Красный", "#FF5F57"), ("Оранжевый", "#FF9F0A"), ("Жёлтый", "#FFD60A"), ("Зелёный", "#32D74B"),
            ("Синий", "#0A84FF"), ("Фиолетовый", "#BF5AF2"), ("Серый", "#98989D")
        };
        public static Brush TagBrushFor(int i) => i < 0 || i >= TagColors.Length ? null : (Brush)new BrushConverter().ConvertFromString(TagColors[i].Color);

        void SetTag(int tag)
        {
            foreach (var i in Selected())
            {
                if (tag < 0) settings.Tags.Remove(i.Path); else settings.Tags[i.Path] = tag;
                i.Tag = tag;
            }
            settings.Save();
        }

        ContextMenu TagMenu()
        {
            var m = new ContextMenu();
            bool any = Selected().Count > 0;
            for (int n = 0; n < TagColors.Length; n++)
            {
                int tag = n;
                var item = Entry(TagColors[n].Name, () => SetTag(tag), null, false, any);
                var p = new StackPanel { Orientation = Orientation.Horizontal };
                p.Children.Add(new System.Windows.Shapes.Ellipse { Width = 11, Height = 11, Fill = TagBrushFor(n), Margin = new Thickness(0, 0, 7, 0) });
                p.Children.Add(new TextBlock { Text = TagColors[n].Name });
                item.Header = p;
                m.Items.Add(item);
            }
            m.Items.Add(new Separator());
            m.Items.Add(Entry("Убрать тег", () => SetTag(-1), null, false, any));
            return m;
        }

        ContextMenu ShareMenu()
        {
            var m = new ContextMenu();
            var sel = InTrash ? new List<Item>() : Selected();
            m.Items.Add(Entry("Скопировать файлы", () => Copy(false), null, false, sel.Count > 0));
            m.Items.Add(Entry("Скопировать путь", () => Clipboard.SetText(sel.Count > 0 ? string.Join("\r\n", sel.Select(i => i.Path)) : Folder)));
            m.Items.Add(Entry("Сжать в ZIP", () => { FileOps.Zip(sel.Select(i => i.Path).ToList(), TargetDir); Reload(); }, null, false, sel.Count > 0));
            m.Items.Add(Entry("Показать в проводнике Windows", () => Process.Start("explorer.exe", sel.Count > 0 ? "/select,\"" + sel[0].Path + "\"" : "\"" + Folder + "\"")));
            return m;
        }
        void Paste(bool move) { if (InTrash) return; FileOps.Paste(TargetDir, move); Reload(); }
        void Trash() { if (InTrash) { DeleteForever(); return; } FileOps.Trash(Selected().Select(i => i.Path)); Reload(); }
        void Duplicate()
        {
            if (InTrash) return;
            foreach (var i in Selected()) FileOps.Transfer(new[] { i.Path }, System.IO.Path.GetDirectoryName(i.Path), false);
            Reload();
        }

        void ShowInfo()
        {
            var sel = Selected();
            new InfoWindow(sel.Count > 0 ? sel.Select(i => i.Path).ToList() : new List<string> { Folder }, Reload) { Owner = this }.Show();
        }

        void QuickLook()
        {
            var sel = Selected();
            if (sel.Count > 0) new PreviewWindow(sel[0]) { Owner = this }.ShowDialog();
        }

        ContextMenu ContextFor()
        {
            if (InTrash) return TrashContext();
            var m = new ContextMenu();
            var sel = Selected();
            if (sel.Count > 0)
            {
                m.Items.Add(Entry("Открыть", OpenSelected, "Ctrl+↓"));
                m.Items.Add(Entry("Быстрый просмотр", QuickLook, "Пробел"));
                m.Items.Add(Entry("Свойства", ShowInfo, "Ctrl+I"));
                m.Items.Add(new Separator());
                m.Items.Add(Entry("Переименовать", BeginRename, "Enter", false, sel.Count == 1));
                m.Items.Add(Entry("Дублировать", Duplicate, "Ctrl+D"));
                m.Items.Add(Entry("Вырезать", () => Copy(true), "Ctrl+X"));
                m.Items.Add(Entry("Скопировать", () => Copy(false), "Ctrl+C"));
                m.Items.Add(Entry("Скопировать путь", () => Clipboard.SetText(string.Join("\r\n", Selected().Select(i => i.Path))), "Ctrl+Alt+C"));
                if (sel.Count == 1 && sel[0].IsDir) m.Items.Add(Entry("Добавить в боковую панель", () => { settings.Favorites.Add(sel[0].Path); settings.Save(); BuildSidebar(); }));
                m.Items.Add(new Separator());
                m.Items.Add(Entry("Переместить в корзину", Trash, "Delete"));
            }
            else
            {
                m.Items.Add(Entry("Новая папка", NewFolder, "Ctrl+Shift+N"));
                m.Items.Add(Entry("Вставить", () => Paste(false), "Ctrl+V", false, Clipboard.ContainsFileDropList()));
                m.Items.Add(Entry("Свойства папки", ShowInfo, "Ctrl+I"));
            }
            return m;
        }

        ContextMenu SortMenu()
        {
            var m = new ContextMenu();
            foreach (var p in new[] { ("Name", "Имя"), ("Date", "Дата изменения"), ("Size", "Размер"), ("Kind", "Тип") })
                m.Items.Add(Entry(p.Item2, () => SortBy(p.Item1), null, sortKey == p.Item1));
            return m;
        }

        internal ContextMenu ActionMenu()
        {
            var m = ContextFor();
            m.Items.Add(new Separator());
            m.Items.Add(Entry("Показывать скрытые файлы", () => { hidden = !hidden; Reload(); }, "Ctrl+Shift+.", hidden));
            m.Items.Add(Entry("Строка пути", TogglePathBar, "Ctrl+Alt+P", settings.PathBar));
            m.Items.Add(Entry("Переход к папке…", () => Try(GoToFolder), "Ctrl+Shift+G"));
            m.Items.Add(SidebarSizeMenu());
            m.Items.Add(Entry("Новое окно", () => new MainWindow(Folder).Show(), "Ctrl+N"));
            m.Items.Add(new Separator());
            m.Items.Add(Entry("Сделать основным проводником", ToggleDefault, null, DefaultManager.Enabled));
            m.Items.Add(Entry("Заменить окна «Открыть» и «Сохранить»", ToggleDialogs, null, FileDialogs.Enabled));
            m.Items.Add(Entry("Углы окон как в Catalina", ToggleCorners, null, Corners.Enabled));
            m.Items.Add(Entry("Тени окон как в Catalina", ToggleShadows, null, WindowShadows.Enabled));
            return m;
        }

        void OnKey(object sender, KeyEventArgs e)
        {
            var mods = Keyboard.Modifiers;
            bool ctrl = (mods & ModifierKeys.Control) != 0, shift = (mods & ModifierKeys.Shift) != 0, alt = (mods & ModifierKeys.Alt) != 0;
            var key = e.Key == Key.System ? e.SystemKey : e.Key;
            if (alt && key == Key.F4) { Close(); e.Handled = true; return; }
            if (key == Key.F11 && pick == null) { e.Handled = true; Try(ToggleFullScreen); return; }
            if (pick != null && PickerKey(key, ctrl, shift, alt)) { e.Handled = true; return; }
            if (ctrl && key == Key.F) { SearchBox.Focus(); SearchBox.SelectAll(); e.Handled = true; return; }
            if (Keyboard.FocusedElement is TextBox t)
            {
                if (t == SearchBox && key == Key.Escape) { SearchBox.Text = ""; active?.Focus(); e.Handled = true; }
                return;
            }
            Action a = null;
            if (alt && !ctrl && key == Key.Left) a = () => Go(-1);
            else if (alt && !ctrl && key == Key.Right) a = () => Go(1);
            else if (alt && key == Key.Up) a = Up;
            else if (ctrl && key == Key.OemOpenBrackets) a = () => Go(-1);
            else if (ctrl && key == Key.OemCloseBrackets) a = () => Go(1);
            else if (ctrl && key == Key.Up) a = Up;
            else if (ctrl && (key == Key.Down || key == Key.O)) a = OpenSelected;
            else if (ctrl && key >= Key.D1 && key <= Key.D4) a = () => SetView(key - Key.D1);
            else if (ctrl && shift && key == Key.N) a = NewFolder;
            else if ((ctrl && shift && key == Key.G) || (ctrl && key == Key.L)) a = GoToFolder;
            else if (ctrl && shift && key == Key.OemPeriod) a = () => { hidden = !hidden; Reload(); };
            else if (ctrl && key == Key.N) a = () => new MainWindow(Folder).Show();
            else if (ctrl && key == Key.W) a = Close;
            else if (ctrl && alt && key == Key.P) a = TogglePathBar;
            else if (ctrl && key == Key.A) a = () => active?.SelectAll();
            else if (ctrl && alt && key == Key.C) a = () => Clipboard.SetText(string.Join("\r\n", Selected().Select(i => i.Path)));
            else if (ctrl && key == Key.C) a = () => Copy(false);
            else if (ctrl && key == Key.X) a = () => Copy(true);
            else if (ctrl && key == Key.V) a = () => Paste(alt);
            else if (ctrl && key == Key.D) a = Duplicate;
            else if (ctrl && key == Key.I) a = ShowInfo;
            else if (key == Key.Delete || (ctrl && key == Key.Back)) a = Trash;
            else if (key == Key.Back) a = Up;
            else if (key == Key.F5) a = Reload;
            else if ((key == Key.Enter || key == Key.F2) && !ctrl) a = BeginRename;
            else if (key == Key.Space) a = QuickLook;
            else if (view == 1 && (key == Key.Right || key == Key.Left) && mods == ModifierKeys.None && Selected().Count == 1 && Selected()[0].IsDir
                     && Selected()[0].IsExpanded != (key == Key.Right)) a = () => ToggleFolder(Selected()[0]);
            if (a == null) return;
            e.Handled = true;
            Try(a);
        }

        // ---------- боковая панель ----------

        bool syncing;

        void SyncSidebar()
        {
            syncing = true;
            Sidebar.SelectedItem = Sidebar.Items.Cast<ListBoxItem>().FirstOrDefault(li => li.Tag is string p && Eq(p.TrimEnd('\\'), Folder.TrimEnd('\\')));
            syncing = false;
        }

        void BuildSidebar()
        {
            syncing = true;
            Sidebar.Items.Clear();
            void Header(string text) => Sidebar.Items.Add(new ListBoxItem
            {
                Content = new TextBlock { Text = text, FontSize = 11, FontWeight = FontWeights.SemiBold, Foreground = Argb(0x80, 0, 0, 0), Margin = new Thickness(9, 9, 0, 3) },
                Height = 26, IsEnabled = false, Style = SidebarStyle()
            });
            void Add(string name, string path, string icon, string shape, bool custom = false)
            {
                if (string.IsNullOrEmpty(path) || !Directory.Exists(path)) return;
                var look = SidebarSizes[settings.SidebarSize];
                var p = new DockPanel { Margin = new Thickness(18, 0, 6, 0) };
                var glyph = SidebarGlyph(icon, shape, look.Icon);
                glyph.Margin = new Thickness(0, 0, look.Gap, 0);
                p.Children.Add(glyph);
                p.Children.Add(new TextBlock { Text = name, FontSize = look.Font, VerticalAlignment = VerticalAlignment.Center, TextTrimming = TextTrimming.CharacterEllipsis });
                var li = new ListBoxItem { Content = p, Tag = path, Height = look.Row, Margin = new Thickness(0, 1, 0, 1), Style = SidebarStyle(), AllowDrop = true };
                li.DragOver += (s, e) => { e.Effects = Effect(e, path); e.Handled = true; };
                li.Drop += (s, e) => { if (pick == null) Drop_(e, path); };
                if (custom)
                {
                    var m = new ContextMenu();
                    m.Items.Add(Entry("Убрать из боковой панели", () => { settings.Favorites.Remove(path); settings.Save(); BuildSidebar(); }));
                    li.ContextMenu = m;
                }
                Sidebar.Items.Add(li);
            }
            string F(Environment.SpecialFolder f) => Environment.GetFolderPath(f);
            var home = F(Environment.SpecialFolder.UserProfile);
            Header("Избранное");
            Add(System.IO.Path.GetFileName(home), home, "SidebarHomeFolder", Glyphs.Home);
            Add("Программы", F(Environment.SpecialFolder.ProgramFiles), "SidebarApplicationsFolder", Glyphs.Folder);
            Add("Изображения", F(Environment.SpecialFolder.MyPictures), "SidebarPicturesFolder", Glyphs.Folder);
            Add("Фильмы", F(Environment.SpecialFolder.MyVideos), "SidebarMoviesFolder", Glyphs.Folder);
            Add("Музыка", F(Environment.SpecialFolder.MyMusic), "SidebarMusicFolder", Glyphs.Folder);
            Add("Загрузки", System.IO.Path.Combine(home, "Downloads"), "SidebarDownloadsFolder", Glyphs.Folder);
            Add("Рабочий стол", F(Environment.SpecialFolder.DesktopDirectory), "SidebarDesktopFolder", Glyphs.Folder);
            Add("Документы", F(Environment.SpecialFolder.MyDocuments), "SidebarDocumentsFolder", Glyphs.Folder);
            foreach (var f in settings.Favorites) Add(System.IO.Path.GetFileName(f.TrimEnd('\\')), f, "SidebarGenericFolder", Glyphs.Folder, true);
            Header("Места");
            foreach (var d in DriveInfo.GetDrives())
            {
                if (!d.IsReady) continue;
                var icon = d.DriveType == DriveType.Removable ? "SidebarRemovableDisk" : d.DriveType == DriveType.CDRom ? "SidebarOpticalDisk"
                    : d.DriveType == DriveType.Network ? "SidebarServerDrive" : "SidebarInternalDisk";
                Add(Volumes.Name(d.Name), d.Name, icon, Glyphs.Disk);
            }
            syncing = false;
            if (Folder != null) SyncSidebar();
        }

        // значок боковой панели в Catalina: чёрный с прозрачностью по форме картинки; у выбранного плотнее
        static FrameworkElement SidebarGlyph(string icon, string shape, double size)
        {
            var img = Assets.Find(icon, (int)size);
            System.Windows.Shapes.Shape s;
            DependencyProperty paint;
            if (img != null)
            {
                s = new System.Windows.Shapes.Rectangle { Width = size, Height = size, OpacityMask = new ImageBrush(img) { Stretch = Stretch.Uniform } };
                paint = System.Windows.Shapes.Shape.FillProperty;
            }
            else
            {
                s = new System.Windows.Shapes.Path { Data = Geometry.Parse(shape), Width = size, Height = size, Stretch = Stretch.Uniform, StrokeThickness = 1.4 };
                paint = System.Windows.Shapes.Shape.StrokeProperty;
            }
            var style = new Style(typeof(System.Windows.Shapes.Shape));
            style.Setters.Add(new Setter(paint, Argb(0x99, 0, 0, 0)));
            var on = new DataTrigger { Binding = new Binding("IsSelected") { RelativeSource = new RelativeSource(RelativeSourceMode.FindAncestor, typeof(ListBoxItem), 1) }, Value = true };
            on.Setters.Add(new Setter(paint, Argb(0xDD, 0, 0, 0)));
            style.Triggers.Add(on);
            s.Style = style;
            return s;
        }

        Style SidebarStyle()
        {
            var s = new Style(typeof(ListBoxItem));
            s.Setters.Add(new Setter(ForegroundProperty, Argb(0xD6, 0, 0, 0)));
            s.Setters.Add(new Setter(FocusVisualStyleProperty, null));
            var template = (ControlTemplate)System.Windows.Markup.XamlReader.Parse(
                "<ControlTemplate xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' TargetType='ListBoxItem'>" +
                "<Border x:Name='b' Background='Transparent'><ContentPresenter VerticalAlignment='Center'/></Border>" +
                "<ControlTemplate.Triggers><Trigger Property='IsSelected' Value='True'><Setter TargetName='b' Property='Background' Value='#38000000'/></Trigger></ControlTemplate.Triggers></ControlTemplate>");
            s.Setters.Add(new Setter(TemplateProperty, template));
            return s;
        }
    }
}
