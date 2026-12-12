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
        string sortKey = "Name";
        bool sortDesc;
        CancellationTokenSource loading;
        FileSystemWatcher watcher;
        readonly DispatcherTimer refresh = new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(400) };
        readonly DispatcherTimer searchDelay = new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(350) };
        readonly Settings settings = Settings.Load();
        ListBox active;
        Point dragStart;
        Item dragItem;
        bool collapseOnUp;

        public MainWindow(string start)
        {
            InitializeComponent();
            FontFamily = Assets.Font;
            view = settings.View;
            hidden = settings.Hidden;
            SideColumn.Width = new GridLength(settings.SidebarWidth);

            BtnClose.MouseLeftButtonUp += (s, e) => Close();
            BtnMin.MouseLeftButtonUp += (s, e) => WindowState = WindowState.Minimized;
            BtnMax.MouseLeftButtonUp += (s, e) => WindowState = WindowState == WindowState.Maximized ? WindowState.Normal : WindowState.Maximized;
            StateChanged += (s, e) => Root.Margin = new Thickness(WindowState == WindowState.Maximized ? 7 : 0);

            SetButton(BtnBack, "NSGoLeftTemplate", "‹");
            SetButton(BtnForward, "NSGoRightTemplate", "›");
            SetButton(View0, "NSIconViewTemplate", "▦");
            SetButton(View1, "NSListViewTemplate", "≡");
            SetButton(View2, "NSColumnViewTemplate", "▥");
            SetButton(View3, "NSFlowViewTemplate", "▣");
            SetButton(BtnSort, "NSSortTemplate", "⇅");
            SetButton(BtnAction, "NSActionTemplate", "⚙");
            SetButton(BtnInfo, "ToolbarInfo", "ⓘ");
            BtnBack.Click += (s, e) => Go(-1);
            BtnForward.Click += (s, e) => Go(1);
            var views = new[] { View0, View1, View2, View3 };
            for (int i = 0; i < 4; i++) { int n = i; views[i].Click += (s, e) => SetView(n); }
            BtnSort.Click += (s, e) => Popup(BtnSort, SortMenu());
            BtnAction.Click += (s, e) => Popup(BtnAction, ActionMenu());
            BtnInfo.Click += (s, e) => ShowInfo();

            BuildColumns();
            foreach (var box in new ListBox[] { ListMode, IconMode, Strip }) Wire(box);
            Sidebar.SelectionChanged += (s, e) =>
            {
                if (Sidebar.SelectedItem is ListBoxItem li && li.Tag is string p && !Eq(p, Folder)) Open(p);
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
                settings.View = view; settings.Hidden = hidden; settings.SidebarWidth = SideColumn.ActualWidth; settings.Save();
                watcher?.Dispose();
            };
            SourceInitialized += (s, e) =>
            {
                Backdrop.HideSystemButtons(this);
                Translucent = Backdrop.Apply(this);
                if (!Translucent) return;
                Sidebar.Background = new SolidColorBrush(Color.FromArgb(0x9C, 0xE6, 0xE8, 0xEE));
                Toolbar.Background = new LinearGradientBrush(Color.FromArgb(0xD8, 0xE9, 0xE9, 0xE9), Color.FromArgb(0xD8, 0xD5, 0xD5, 0xD5), 90);
            };
            Open(start);
        }

        public bool Translucent { get; private set; }

        static bool Eq(string a, string b) => string.Equals(a, b, StringComparison.OrdinalIgnoreCase);

        static void SetButton(Button b, string icon, string text)
        {
            var img = Assets.Find(icon);
            if (img != null) b.Content = new Image { Source = img, Height = 14, MaxWidth = 20 };
            else b.Content = new TextBlock { Text = text, FontSize = 15, FontFamily = new FontFamily("Segoe UI Symbol"), Margin = new Thickness(0, -3, 0, 0) };
        }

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
            catch (Exception ex) { MessageBox.Show(ex.Message, "Не получилось"); }
        }

        // ---------- навигация и загрузка ----------

        public void Open(string path, bool remember = true)
        {
            if (!Directory.Exists(path)) return;
            path = System.IO.Path.GetFullPath(path);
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
            var p = Directory.GetParent(Folder);
            if (p != null) Open(p.FullName);
        }

        void Watch(string path)
        {
            watcher?.Dispose();
            watcher = null;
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
                result = await Task.Run(() => query.Length > 0 ? Item.Search(dir, query, hidden, cts.Token) : Item.List(dir, hidden));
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
            var keep = Selected().Select(i => i.Path).ToList();
            Show(Sort(Items));
            Select(keep);
        }

        ListBox Primary => view == 0 ? IconMode : view == 3 ? Strip : ListMode;

        void Show(List<Item> items)
        {
            Items = items;
            ListMode.ItemsSource = view == 1 ? items : null;
            IconMode.ItemsSource = view == 0 ? items : null;
            Strip.ItemsSource = view == 3 ? items : null;
            ListMode.Visibility = view == 1 ? Visibility.Visible : Visibility.Collapsed;
            IconMode.Visibility = view == 0 ? Visibility.Visible : Visibility.Collapsed;
            ColumnMode.Visibility = view == 2 ? Visibility.Visible : Visibility.Collapsed;
            GalleryMode.Visibility = view == 3 ? Visibility.Visible : Visibility.Collapsed;
            if (view == 2) ShowRootColumn();
            else active = Primary;
            if (view == 3) { GalleryImage.Source = null; GalleryName.Text = ""; if (items.Count > 0) Strip.SelectedIndex = 0; }
            UpdateStatus();
        }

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
            var name = System.IO.Path.GetFileName(Folder.TrimEnd('\\'));
            if (name.Length == 0) name = Folder;
            Title = TitleText.Text = name;
            TitleIcon.Source = Item.IconFor(Folder, true);
            BtnBack.IsEnabled = historyAt > 0;
            BtnForward.IsEnabled = historyAt < history.Count - 1;
            var views = new[] { View0, View1, View2, View3 };
            for (int i = 0; i < 4; i++) views[i].Tag = i == view ? "on" : null;

            PathBar.Children.Clear();
            var chain = new List<DirectoryInfo>();
            for (var d = new DirectoryInfo(Folder); d != null; d = d.Parent) chain.Insert(0, d);
            foreach (var d in chain)
            {
                if (PathBar.Children.Count > 0) PathBar.Children.Add(new TextBlock { Text = "  ▸  ", FontSize = 8, Foreground = Brushes.Gray, VerticalAlignment = VerticalAlignment.Center });
                var p = new StackPanel { Orientation = Orientation.Horizontal, Background = Brushes.Transparent };
                p.Children.Add(new Image { Source = Item.IconFor(d.FullName, true), Width = 14, Height = 14, Margin = new Thickness(0, 0, 3, 0) });
                p.Children.Add(new TextBlock { Text = d.Name, FontSize = 11, VerticalAlignment = VerticalAlignment.Center });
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
            GridViewColumn Col(string title, string key, double width, string path, DataTemplate tpl = null, bool right = false)
            {
                var c = new GridViewColumn { Header = new GridViewColumnHeader { Content = title, Tag = key, Style = (Style)FindResource("Header") }, Width = width };
                if (tpl != null) c.CellTemplate = tpl;
                else
                {
                    var f = new FrameworkElementFactory(typeof(TextBlock));
                    f.SetBinding(TextBlock.TextProperty, new Binding(path));
                    f.SetValue(TextBlock.OpacityProperty, 0.75);
                    f.SetValue(TextBlock.MarginProperty, new Thickness(2, 0, right ? 8 : 0, 0));
                    f.SetValue(TextBlock.TextTrimmingProperty, TextTrimming.CharacterEllipsis);
                    if (right)
                    {
                        f.SetValue(TextBlock.TextAlignmentProperty, TextAlignment.Right);
                        f.SetValue(FrameworkElement.WidthProperty, width - 26);
                    }
                    c.CellTemplate = new DataTemplate { VisualTree = f };
                }
                return c;
            }
            g.Columns.Add(Col("Имя", "Name", 340, null, (DataTemplate)FindResource("NameCell")));
            g.Columns.Add(Col("Дата изменения", "Date", 180, "DateText"));
            g.Columns.Add(Col("Размер", "Size", 90, "SizeText", null, true));
            g.Columns.Add(Col("Тип", "Kind", 150, "Kind"));
            ListMode.View = g;
            ListMode.AddHandler(ButtonBase.ClickEvent, new RoutedEventHandler((s, e) =>
            {
                if (e.OriginalSource is GridViewColumnHeader h && h.Tag is string key) SortBy(key);
            }));
        }

        ListBox MakeColumn(string dir, List<Item> items)
        {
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
                if (box.SelectedItems.Count > 0 || box == active) active = box;
                if (view == 2) ColumnPicked(box);
                if (view == 3 && box.SelectedItem is Item i)
                {
                    GalleryImage.Source = Item.IsImage(i.Path) ? Item.LoadImage(i.Path, 1200) ?? i.Icon : i.Icon;
                    GalleryName.Text = i.Name;
                }
                UpdateStatus();
            };
            box.MouseDoubleClick += (s, e) =>
            {
                if (e.ChangedButton == MouseButton.Left && !InChrome(e.OriginalSource) && ItemAt(e.OriginalSource) != null) OpenSelected();
            };
            box.PreviewMouseLeftButtonDown += (s, e) =>
            {
                dragItem = null; collapseOnUp = false;
                if (InChrome(e.OriginalSource)) return;
                var item = ItemAt(e.OriginalSource);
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
                if (paths.Length > 0) DragDrop.DoDragDrop(box, new DataObject(DataFormats.FileDrop, paths), DragDropEffects.Copy | DragDropEffects.Move);
            };
            box.DragOver += (s, e) => { e.Effects = Effect(e, DropDir(box, e)); e.Handled = true; };
            box.Drop += (s, e) => { Drop_(e, DropDir(box, e)); };
            box.PreviewMouseRightButtonDown += (s, e) =>
            {
                active = box;
                var item = ItemAt(e.OriginalSource);
                if (item == null) box.UnselectAll();
                else if (!box.SelectedItems.Contains(item)) { box.UnselectAll(); box.SelectedItem = item; }
                box.Focus();
            };
            box.ContextMenuOpening += (s, e) => { e.Handled = true; if (!InChrome(e.OriginalSource)) Popup2(ContextFor()); };
        }

        static void Popup2(ContextMenu m) { m.Placement = PlacementMode.MousePoint; m.IsOpen = true; }

        string DropDir(ListBox box, DragEventArgs e)
        {
            var i = ItemAt(e.OriginalSource);
            return i != null && i.IsDir ? i.Path : box.Tag as string ?? Folder;
        }

        static DragDropEffects Effect(DragEventArgs e, string dir)
        {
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
            var files = (string[])e.Data.GetData(DataFormats.FileDrop);
            if (files.Any(f => Eq(f, dir))) return;
            Try(() => FileOps.Transfer(files, dir, fx == DragDropEffects.Move));
            e.Effects = DragDropEffects.None; // файлы уже перемещены нами
            Reload();
        }

        // ---------- команды ----------

        void OpenSelected()
        {
            var sel = Selected();
            if (sel.Count == 0) return;
            if (sel.Count == 1 && sel[0].IsDir) { Open(sel[0].Path); return; }
            foreach (var i in sel.Where(i => !i.IsDir))
                Try(() => Process.Start(new ProcessStartInfo(i.Path) { UseShellExecute = true, WorkingDirectory = System.IO.Path.GetDirectoryName(i.Path) }));
        }

        internal void BeginRename()
        {
            var sel = Selected();
            if (sel.Count != 1 || view == 3) return;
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
            var path = FileOps.NewFolder(TargetDir);
            Reload();
            Loaded_.ContinueWith(_ => { Select(new List<string> { path }); BeginRename(); }, TaskScheduler.FromCurrentSynchronizationContext());
        }

        void Copy(bool cut) => FileOps.ToClipboard(Selected().Select(i => i.Path), cut);
        void Paste(bool move) { FileOps.Paste(TargetDir, move); Reload(); }
        void Trash() { FileOps.Trash(Selected().Select(i => i.Path)); Reload(); }
        void Duplicate()
        {
            foreach (var i in Selected()) FileOps.Transfer(new[] { i.Path }, System.IO.Path.GetDirectoryName(i.Path), false);
            Reload();
        }

        void ShowInfo()
        {
            var sel = Selected();
            new InfoWindow(sel.Count > 0 ? sel.Select(i => i.Path).ToList() : new List<string> { Folder }) { Owner = this }.Show();
        }

        void QuickLook()
        {
            var sel = Selected();
            if (sel.Count > 0) new PreviewWindow(sel[0]) { Owner = this }.ShowDialog();
        }

        ContextMenu ContextFor()
        {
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

        ContextMenu ActionMenu()
        {
            var m = ContextFor();
            m.Items.Add(new Separator());
            m.Items.Add(Entry("Показывать скрытые файлы", () => { hidden = !hidden; Reload(); }, "Ctrl+Shift+.", hidden));
            m.Items.Add(Entry("Новое окно", () => new MainWindow(Folder).Show(), "Ctrl+N"));
            m.Items.Add(Entry("Открыть папку значков", () => Process.Start("explorer.exe", "\"" + Assets.IconDir + "\"")));
            m.Items.Add(Entry("Открыть папку шрифтов", () => Process.Start("explorer.exe", "\"" + Assets.FontDir + "\"")));
            return m;
        }

        void OnKey(object sender, KeyEventArgs e)
        {
            var mods = Keyboard.Modifiers;
            bool ctrl = (mods & ModifierKeys.Control) != 0, shift = (mods & ModifierKeys.Shift) != 0, alt = (mods & ModifierKeys.Alt) != 0;
            var key = e.Key == Key.System ? e.SystemKey : e.Key;
            if (alt && key == Key.F4) { Close(); e.Handled = true; return; }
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
            else if (ctrl && shift && key == Key.OemPeriod) a = () => { hidden = !hidden; Reload(); };
            else if (ctrl && key == Key.N) a = () => new MainWindow(Folder).Show();
            else if (ctrl && key == Key.W) a = Close;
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
            if (a == null) return;
            e.Handled = true;
            Try(a);
        }

        // ---------- боковая панель ----------

        void BuildSidebar()
        {
            Sidebar.Items.Clear();
            void Header(string text) => Sidebar.Items.Add(new ListBoxItem
            {
                Content = new TextBlock { Text = text, FontSize = 11, FontWeight = FontWeights.SemiBold, Foreground = Brushes.Gray, Margin = new Thickness(8, 6, 0, 2) },
                IsEnabled = false, Style = (Style)FindResource("Row")
            });
            void Add(string name, string path, string icon, bool custom = false)
            {
                if (string.IsNullOrEmpty(path) || !Directory.Exists(path)) return;
                var p = new DockPanel { Height = 22, Margin = new Thickness(12, 0, 6, 0) };
                p.Children.Add(new Image { Source = Assets.Find(icon) ?? Item.IconFor(path, true), Width = 18, Height = 18, Margin = new Thickness(0, 0, 6, 0) });
                p.Children.Add(new TextBlock { Text = name, FontSize = 13, VerticalAlignment = VerticalAlignment.Center, TextTrimming = TextTrimming.CharacterEllipsis });
                var li = new ListBoxItem { Content = p, Tag = path, Style = SidebarStyle(), AllowDrop = true };
                li.DragOver += (s, e) => { e.Effects = Effect(e, path); e.Handled = true; };
                li.Drop += (s, e) => Drop_(e, path);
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
            Add(System.IO.Path.GetFileName(home), home, "SidebarHomeFolder");
            Add("Программы", F(Environment.SpecialFolder.ProgramFiles), "SidebarApplicationsFolder");
            Add("Рабочий стол", F(Environment.SpecialFolder.DesktopDirectory), "SidebarDesktopFolder");
            Add("Документы", F(Environment.SpecialFolder.MyDocuments), "SidebarDocumentsFolder");
            Add("Загрузки", System.IO.Path.Combine(home, "Downloads"), "SidebarDownloadsFolder");
            Add("Изображения", F(Environment.SpecialFolder.MyPictures), "SidebarPicturesFolder");
            Add("Фильмы", F(Environment.SpecialFolder.MyVideos), "SidebarMoviesFolder");
            Add("Музыка", F(Environment.SpecialFolder.MyMusic), "SidebarMusicFolder");
            foreach (var f in settings.Favorites) Add(System.IO.Path.GetFileName(f.TrimEnd('\\')), f, "SidebarGenericFolder", true);
            Header("Места");
            foreach (var d in DriveInfo.GetDrives())
            {
                if (!d.IsReady) continue;
                var icon = d.DriveType == DriveType.Removable ? "SidebarRemovableDisk" : d.DriveType == DriveType.CDRom ? "SidebarOpticalDisk"
                    : d.DriveType == DriveType.Network ? "SidebarServerDrive" : "SidebarInternalDisk";
                var label = "";
                try { label = d.VolumeLabel; } catch { }
                Add((label.Length > 0 ? label : "Диск") + " (" + d.Name.TrimEnd('\\') + ")", d.Name, icon);
            }
        }

        Style SidebarStyle()
        {
            var s = new Style(typeof(ListBoxItem), (Style)FindResource("Row"));
            var t = new Trigger { Property = ListBoxItem.IsSelectedProperty, Value = true };
            t.Setters.Add(new Setter(ForegroundProperty, Brushes.Black));
            s.Triggers.Add(t);
            var template = (ControlTemplate)System.Windows.Markup.XamlReader.Parse(
                "<ControlTemplate xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' TargetType='ListBoxItem'>" +
                "<Border x:Name='b' Background='Transparent' Padding='0,1'><ContentPresenter/></Border>" +
                "<ControlTemplate.Triggers><Trigger Property='IsSelected' Value='True'><Setter TargetName='b' Property='Background' Value='#C3C5CB'/></Trigger></ControlTemplate.Triggers></ControlTemplate>");
            s.Setters.Add(new Setter(TemplateProperty, template));
            return s;
        }
    }
}
