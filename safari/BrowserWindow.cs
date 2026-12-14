using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shell;
using System.Windows.Threading;
using Microsoft.Web.WebView2.Core;
using Microsoft.Web.WebView2.Wpf;

namespace MacSafari
{
    public partial class BrowserWindow : Window
    {
        public static string ProfileDir = Path.Combine(Store.Root, "profile");
        static Task<CoreWebView2Environment> environment;

        static Task<CoreWebView2Environment> Environment_() => environment ?? (environment =
            CoreWebView2Environment.CreateAsync(null, ProfileDir, new CoreWebView2EnvironmentOptions { AreBrowserExtensionsEnabled = true, ScrollBarStyle = CoreWebView2ScrollbarStyle.FluentOverlay }));

        internal static bool Silent;
        readonly bool isPrivate;
        internal bool IsPrivate => isPrivate;
        internal static BrowserWindow LastActive;
        internal readonly List<Tab> tabs = new List<Tab>();
        internal Tab current;
        readonly List<string> closed = new List<string>();

        readonly DockPanel root = new DockPanel();
        readonly Grid toolbar = new Grid { Height = 38 };
        internal readonly TabStrip tabStrip;
        bool translucent;
        readonly Grid tabBar = new Grid();
        readonly Border toolbarBorder, tabBarBorder, favBarBorder, sidebar;
        readonly StackPanel favBar = new StackPanel { Orientation = Orientation.Horizontal, Margin = new Thickness(8, 0, 8, 0) };
        internal readonly Grid content = new Grid { Background = Brushes.White };
        readonly Grid pages = new Grid();
        internal readonly ScrollViewer startPage = Ui.Scroll();
        internal readonly ScrollViewer overview = Ui.Scroll();
        readonly StackPanel sideList = new StackPanel { Margin = new Thickness(8) };
        readonly MacButton back, forward, side, share, grid, downloadsButton, keyButton, plus, newTabButton;
        bool sideHistory;

        public BrowserWindow(bool isPrivate = false, string url = null)
        {
            this.isPrivate = isPrivate;
            if (!isPrivate) Activated += (s, e) => LastActive = this;
            Title = "Safari";
            Width = 1100; Height = 720; MinWidth = 520; MinHeight = 320;
            WindowStartupLocation = WindowStartupLocation.CenterScreen;
            // сглаживание без цветной каймы, как в macOS
            TextOptions.SetTextRenderingMode(this, TextRenderingMode.Grayscale);
            FontFamily = Ui.Font; UseLayoutRounding = true; SnapsToDevicePixels = true; Background = Brushes.White;
            RenderOptions.SetBitmapScalingMode(this, BitmapScalingMode.HighQuality);
            WindowChrome.SetWindowChrome(this, new WindowChrome { CaptionHeight = 38, ResizeBorderThickness = new Thickness(5), GlassFrameThickness = new Thickness(0, 0, 0, 1), CornerRadius = new CornerRadius(0), UseAeroCaptionButtons = false });

            tabStrip = new TabStrip(this);
            back = Ui.Button(Ui.Icon("GoLeft", 0.7), 26, () => current?.Core?.GoBack(), "Назад");
            forward = Ui.Button(Ui.Icon("GoRight", 0.7), 26, () => current?.Core?.GoForward(), "Вперёд");
            var sideIcon = Ui.Icon("Sidebar"); 
            side = Ui.Button(sideIcon, 39, ToggleSidebar, "Боковое меню");
            share = Ui.Button(Ui.Icon("Share"), 38, ShowShare, "Поделиться");
            grid = Ui.Button(Ui.Icon("ToolbarButtonTabOverviewTemplate"), 39, ToggleOverview, "Все вкладки");
            // снимок делаем заранее, ещё при наведении на кнопку
            grid.MouseEnter += (s, e) => { if (current != null && overview.Visibility != Visibility.Visible) Snapshot(current); };
            downloadsButton = Ui.Button(Ui.Icon("DownloadsCircle"), 38, ShowDownloads, "Загрузки");
            downloadsButton.Visibility = Visibility.Collapsed;
            keyButton = Ui.Button(new System.Windows.Shapes.Path { Data = Geometry.Parse("M4.5,3.5 a3,3 0 1,0 0.01,0 Z M7.5,6.5 H15 V9.5 M12,6.5 V8.5"), Stroke = Ui.Rgb(0xA6000000), StrokeThickness = 1.3, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center }, 30, ShowPasswords, "Пароли iCloud");
            keyButton.Visibility = Visibility.Collapsed;
            plus = Ui.Button(Ui.Icon("Plus", 0.6), 25, () => NewTab(null, true), "Новая вкладка", true);
            newTabButton = Ui.Button(Ui.Icon("Plus", 0.6), 25, () => NewTab(null, true), "Новая вкладка", true);
            newTabButton.Height = 25; newTabButton.HorizontalAlignment = HorizontalAlignment.Right; newTabButton.VerticalAlignment = VerticalAlignment.Bottom;
            newTabButton.Background = Ui.Rgb(0x14000000);

            BuildToolbar();
            // светлая кромка по верху и бокам окна
            toolbarBorder = new Border { Child = toolbar, BorderThickness = new Thickness(1, 1, 1, 0), BorderBrush = Ui.Rgb(0x8CFFFFFF) };
            DockPanel.SetDock(toolbarBorder, Dock.Top);
            root.Children.Add(toolbarBorder);

            favBarBorder = new Border { Height = 22, ClipToBounds = true, Child = favBar, BorderThickness = new Thickness(0, 0, 0, 1), BorderBrush = Ui.Rgb(0xFFBFBDBF) };
            DockPanel.SetDock(favBarBorder, Dock.Top);
            root.Children.Add(favBarBorder);

            tabBar.ColumnDefinitions.Add(new ColumnDefinition());
            tabBar.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(25) });
            tabBar.Children.Add(tabStrip);
            Grid.SetColumn(plus, 1); plus.Height = 23; tabBar.Children.Add(plus);
            // «+» отделён чертой на всю высоту строки
            var divider = new Border { Width = 1, HorizontalAlignment = HorizontalAlignment.Left, Background = Ui.Rgb(0xFF9C9C9C), IsHitTestVisible = false };
            Grid.SetColumn(divider, 1); tabBar.Children.Add(divider);
            tabBarBorder = new Border { Height = 25, ClipToBounds = true, Visibility = Visibility.Collapsed, Child = tabBar, BorderThickness = new Thickness(0, 1, 0, 1), BorderBrush = Ui.Rgb(0xFFA8A8A8), Background = TabStrip.InactiveFill };
            DockPanel.SetDock(tabBarBorder, Dock.Top);
            root.Children.Add(tabBarBorder);

            sidebar = new Border
            {
                Width = 300, ClipToBounds = true, Visibility = Visibility.Collapsed, BorderThickness = new Thickness(0, 0, 1, 0), BorderBrush = Ui.Rgb(0xFFD0D0D0), Background = Ui.Rgb(0xFFF1F0F1),
                Child = Ui.Scroll(sideList)
            };
            DockPanel.SetDock(sidebar, Dock.Left);
            root.Children.Add(sidebar);

            overview.Background = Ui.Rgb(0xFFDCDADC);
            overview.Visibility = Visibility.Collapsed;
            startPage.Visibility = Visibility.Collapsed;
            content.Children.Add(pages);
            content.Children.Add(startPage);
            content.Children.Add(dissolve);
            content.Children.Add(overview);
            DockPanel.SetDock(BuildFindBar(), Dock.Top);
            root.Children.Add(findBar);
            content.ClipToBounds = true;
            root.Children.Add(content);
            Content = root;
            // страницы WebView2 рисуются поверх всего: на время снимка прячутся
            Frost.Attach(this, () => translucent, hide => { if (!current.StartPage) current.View.Visibility = hide ? Visibility.Hidden : Visibility.Visible; });

            Activated += (s, e) => Paint();
            Deactivated += (s, e) => Paint();
            Activated += (s, e) => { if (translucent) Backdrop.KeepBackdrop(this); };
            Deactivated += (s, e) => { if (translucent) Dispatcher.BeginInvoke(DispatcherPriority.Background, new Action(() => Backdrop.KeepBackdrop(this))); };
            Icons.Changed += IconsChanged;
            Deactivated += (s, e) => LeaveTop();
            Activated += (s, e) => { if (full) Cover(new System.Windows.Interop.WindowInteropHelper(this).Handle); };
                        PreviewKeyDown += OnKey;
            Loaded += (s, e) => Dispatcher.BeginInvoke(DispatcherPriority.Background, new Action(() => started.TrySetResult(true)));
            SourceInitialized += (s, e) =>
            {
                var h = new System.Windows.Interop.WindowInteropHelper(this).Handle;
                Backdrop.HideSystemButtons(this);
                Backdrop.ComposedFrame(this);
                BuildNativeMenu(h);
                int small = 3; // скругление углов поменьше, как в Catalina
                DwmSetWindowAttribute(h, 33, ref small, 4);
                translucent = !Store.Data.NoBlur && Backdrop.Apply(this);
                RemoveCaption(h);
                if (translucent)
                {
                    startPage.Background = Ui.Rgb(0xC0B6B5B9);
                    overview.Background = Ui.Rgb(0x12000000);   // размытие окна и чёрный 7 % поверх, как в Safari
                    sidebar.Background = Ui.Rgb(0xD0ECEBEE);
                }
            };
            startPage.Background = Ui.Rgb(0xFFC6C5C9);
            Closing += (s, e) =>
            {
                if (!isPrivate) Store.Data.Session = tabs.Where(x => !x.StartPage && !x.Pinned).Select(x => x.Url).ToList();
                // окно в macOS пропадает сразу; без этого его «сплющивает» анимация закрытия
                Backdrop.VanishNow(this);
            };
            Closed += (s, e) => { Icons.Changed -= IconsChanged; Store.Save(); foreach (var t in tabs) t.View.Dispose(); };

            if (!isPrivate && url == null)
                foreach (var pinned in Store.Data.Pinned.ToList()) { var p = NewTab(pinned, false); p.Pinned = true; }
            var session = !isPrivate && url == null && Store.Data.OpenAtStart == 1 && !Application.Current.Windows.OfType<BrowserWindow>().Any(x => x != this)
                ? Store.Data.Session.ToList() : new System.Collections.Generic.List<string>();
            // окно начинается с «Избранного», оно всегда остаётся первой (после закреплённых) вкладкой
            if (url == null) NewTab(null, true, null, true);
            foreach (var u in session) NewTab(u, true);
            if (url != null) NewTab(url, true);
            tabsAnimate = true;
            Paint();
            UpdateFavorites();
        }

        // ---------------------------------------------------------------- tabs

        internal Tab NewTab(string url, bool select, Tab parent = null, bool home = false, bool veiled = false)
        {
            // что открывать в новой вкладке — из настроек
            bool blank = false;
            if (url == null && !home && current != null && Store.Data.NewTabs == 1) url = Store.Data.Homepage;
            else if (url == null && !home && current != null && Store.Data.NewTabs == 2) blank = true;
            var t = new Tab { Veiled = veiled, Home = home, Parent = parent, View = new WebView2 { Visibility = Visibility.Hidden } };
            if (blank) { url = "about:blank"; }
            if (isPrivate) t.View.CreationProperties = new CoreWebView2CreationProperties { UserDataFolder = ProfileDir + "-private", IsInPrivateModeEnabled = true };
            if (url != null) { t.StartPage = false; t.Url = url; t.Title = blank ? "Без названия" : url; t.Pending = url; }
            tabs.Add(t);
            pages.Children.Add(t.View);
            var ready = Start(t);
            if (select || current == null) Select(t);
            else UpdateTabs();
            return t;
        }

        readonly TaskCompletionSource<bool> started = new TaskCompletionSource<bool>();

        async Task Start(Tab t)
        {
            // WebView2 can only be created once the message loop runs
            await started.Task;
            // движок страницы создаётся долго и подвешивает окно: для пустой вкладки ждём, пока она доедет
            if (t.StartPage && tabsAnimate) await Task.Delay(420);
            if (!tabs.Contains(t)) return;
            try
            {
                if (isPrivate) await t.View.EnsureCoreWebView2Async();
                else await t.View.EnsureCoreWebView2Async(await Environment_());
            }
            catch (ObjectDisposedException) { return; }
            catch (Exception e)
            {
                if (Silent) File.AppendAllText(Path.Combine(Store.Root, "log.txt"), "FAIL webview " + e + "\r\n");
                else MessageBox.Show(this, "Не удалось запустить WebView2: " + e.Message, "Safari");
                return;
            }
            var c = t.Core;
            c.Settings.IsStatusBarEnabled = false;
            await Prepare(c);
            c.ContextMenuRequested += OnPageMenu;
            c.FaviconChanged += async (s, e) =>
            {
                try
                {
                    if (string.IsNullOrEmpty(c.FaviconUri)) t.Favicon = null;
                    else
                    {
                        using (var picture = await c.GetFaviconAsync(CoreWebView2FaviconImageFormat.Png))
                        {
                            var ms = new MemoryStream();
                            await picture.CopyToAsync(ms);
                            ms.Position = 0;
                            var b = new BitmapImage();
                            b.BeginInit(); b.CacheOption = BitmapCacheOption.OnLoad; b.StreamSource = ms; b.EndInit(); b.Freeze();
                            t.Favicon = b;
                            if (!isPrivate) Icons.OfferSmall(c.Source, ms.ToArray());
                        }
                    }
                    UpdateTabs();
                }
                catch (Exception) { }
            };
            if (Store.Data.Downloads != null) try { c.Profile.DefaultDownloadFolderPath = Store.Data.Downloads; } catch (Exception) { }
            c.NavigationStarting += (s, e) => { t.ReaderAvailable = t.ReaderOn = false; t.Loading = true; t.Progress = 0.15; t.StartPage = false; if (!e.Uri.StartsWith("data:")) t.Url = e.Uri; Refresh(t); };
            c.ContentLoading += (s, e) => { t.Progress = 0.6; Refresh(t); };
            c.DOMContentLoaded += (s, e) => { t.Progress = 0.85; t.Ready?.Invoke(false); Refresh(t); };
            c.NavigationCompleted += (s, e) =>
            {
                t.Loading = false; t.Progress = 0;
                t.Ready?.Invoke(true);
                if (e.IsSuccess && !isPrivate) Store.Visit(c.Source, c.DocumentTitle);
                Refresh(t);
                if (t == current) Snapshot(t);
                if (e.IsSuccess) { DetectReader(t); if (!isPrivate) OfferIcon(t); }
            };
            c.SourceChanged += (s, e) => { if (c.Source != "about:blank") t.Url = c.Source; Refresh(t); };
            c.DocumentTitleChanged += (s, e) => { if (!string.IsNullOrEmpty(c.DocumentTitle)) t.Title = c.DocumentTitle; Refresh(t); };
            c.HistoryChanged += (s, e) => Refresh(t);
            c.IsDocumentPlayingAudioChanged += (s, e) => UpdateTabs();
            c.IsMutedChanged += (s, e) => UpdateTabs();
            c.NewWindowRequested += (s, e) =>
            {
                // pop-ups with their own size stay windows (sign-in forms), links become tabs
                if (e.WindowFeatures.HasSize) return;
                e.Handled = true;
                NewTab(e.Uri, true, t);
            };
            c.WindowCloseRequested += (s, e) => CloseTab(t);
            c.ContainsFullScreenElementChanged += (s, e) => { if (t == current) UpdateFullScreen(); };
            c.DownloadStarting += OnDownload;
            if (!isPrivate)
            {
                await ICloud.Load(c.Profile);
                UpdateExtensionButtons();
                await Extensions.LoadAll(c.Profile);
                UpdateExtensionButtons();
            }
            if (t.Pending != null) { c.Navigate(t.Pending); t.Pending = null; }
        }

        internal void Select(Tab t)
        {
            if (current != null && current != t) { Snapshot(current); if (tabsAnimate) Anim.Set(progress, WidthProperty, 0); }
            if (current != t) HideFind();
            current = t;
            if (address.IsKeyboardFocused) { suggestions.IsOpen = false; Keyboard.ClearFocus(); }
            overview.Visibility = Visibility.Collapsed;
            address.Opacity = 0;
            foreach (var x in tabs) { Park(x, x.Veiled); x.View.Visibility = x == t && !t.StartPage ? Visibility.Visible : Visibility.Hidden; }
            Refresh(t);
            UpdateFullScreen();
            if (t.StartPage) Dispatcher.BeginInvoke(DispatcherPriority.Input, new Action(FocusAddress));
        }

        /// <summary>Which tab comes forward when one is closed: the tab it was opened from, else the right neighbour.</summary>
        internal Tab AfterClosing(Tab t)
        {
            if (t.Parent != null && tabs.Contains(t.Parent)) return t.Parent;
            int i = tabs.IndexOf(t);
            return i + 1 < tabs.Count ? tabs[i + 1] : i > 0 ? tabs[i - 1] : null;
        }

        internal void CloseTab(Tab t)
        {
            var next = AfterClosing(t);
            if (next == null) { Close(); return; }
            if (!t.StartPage) closed.Add(t.Url);
            var wasCurrent = t == current;
            tabs.Remove(t);
            pages.Children.Remove(t.View);
            t.View.Dispose();
            foreach (var x in tabs) if (x.Parent == t) x.Parent = null;
            if (t.Pinned) SavePinned();
            if (overview.Visibility == Visibility.Visible)
            {
                // обзор остаётся на месте: без переключения на страницу и повторного «влёта»
                if (wasCurrent) current = next;
                FillOverview(false);
                Refresh(current);
            }
            else if (wasCurrent) { current = null; Select(next); }
            else UpdateTabs();
        }

        /// <summary>Ctrl+W on a pinned tab does not close it: the first ordinary tab is selected instead.</summary>
        internal void CloseKey()
        {
            if (current.Pinned)
            {
                var first = tabs.FirstOrDefault(x => !x.Pinned);
                if (first != null) { Select(first); return; }
            }
            CloseTab(current);
        }

        void Reopen()
        {
            if (closed.Count == 0) return;
            var url = closed[closed.Count - 1];
            closed.RemoveAt(closed.Count - 1);
            NewTab(url, true);
        }

        internal void TogglePin(Tab t)
        {
            t.Pinned = !t.Pinned;
            tabs.Remove(t);
            tabs.Insert(tabs.Count(x => x.Pinned), t);
            SavePinned();
            UpdateTabs();
        }

        /// <summary>Вкладка уезжает в отдельное окно (перетаскиванием вниз или из меню).</summary>
        internal void Detach(Tab t)
        {
            if (tabs.Count < 2) return;
            var w = new BrowserWindow(isPrivate, t.StartPage ? null : t.Url);
            w.Show();
            CloseTab(t);
        }

        void IconsChanged()
        {
            iconVersion++;
            if (current != null && current.StartPage) FillStartPage();
        }

        async void OfferIcon(Tab t)
        {
            try
            {
                var json = await t.Core.ExecuteScriptAsync("(function(){return Array.from(document.querySelectorAll('link[rel~=icon],link[rel^=apple-touch-icon]'))" +
                    ".map(function(l){return{h:l.href,r:(l.rel.indexOf('apple')==0?10000:0)+(parseInt(l.getAttribute('sizes'))||0)}}).filter(function(x){return !/\\.svg($|\\?)/.test(x.h)})" +
                    ".sort(function(a,b){return b.r-a.r}).map(function(x){return x.h})})()");
                var links = new System.Web.Script.Serialization.JavaScriptSerializer().Deserialize<string[]>(json);
                if (links != null && links.Length > 0) Icons.Offer(t.Url, links);
            }
            catch (Exception) { }
        }

        internal void ApplyDownloads()
        {
            foreach (var t in tabs) if (t.Core != null && Store.Data.Downloads != null) try { t.Core.Profile.DefaultDownloadFolderPath = Store.Data.Downloads; } catch (Exception) { }
        }

        [System.Runtime.InteropServices.DllImport("dwmapi.dll")] static extern int DwmSetWindowAttribute(IntPtr hwnd, int attr, ref int value, int size);

        internal void SavePinned()
        {
            if (isPrivate) return;
            Store.Data.Pinned = tabs.Where(x => x.Pinned && !x.StartPage).Select(x => x.Url).ToList();
            Store.Save();
        }

        void Step(int d) => Select(tabs[(tabs.IndexOf(current) + d + tabs.Count) % tabs.Count]);

        async void Snapshot(Tab t) => await Capture(t);

        Task Capture(Tab t)
        {
            if (t.Capturing != null && !t.Capturing.IsCompleted && (DateTime.UtcNow - t.CaptureStarted).TotalSeconds < 2) return t.Capturing;
            t.CaptureStarted = DateTime.UtcNow;
            return t.Capturing = SnapshotAsync(t);
        }

        async Task SnapshotAsync(Tab t)
        {
            if (t.StartPage && startPicture != null && Math.Abs(startPicture.Width - startPage.ActualWidth) < 2) { t.Preview = startPicture; return; }
            // начальная страница — это наши элементы, её снимаем сами
            if (t.StartPage && startPage.Visibility == Visibility.Visible && startPage.ActualWidth > 1 && startPage.ActualHeight > 1)
            {
                var dpi = VisualTreeHelper.GetDpi(startPage).DpiScaleX;
                var k = dpi;
                var visual = new DrawingVisual();
                using (var dc = visual.RenderOpen())
                    dc.DrawRectangle(new VisualBrush(startPage), null, new Rect(0, 0, startPage.ActualWidth * k, startPage.ActualHeight * k));
                var picture = new RenderTargetBitmap((int)(startPage.ActualWidth * k), Math.Max(1, (int)(startPage.ActualHeight * k)), 96, 96, PixelFormats.Pbgra32);
                picture.Render(visual);
                picture.Freeze();
                t.Preview = startPicture = picture;
                return;
            }
            if (t.StartPage || t.Core == null || t.View.Visibility != Visibility.Visible) return;
            try
            {
                var ms = new MemoryStream();
                await t.Core.CapturePreviewAsync(CoreWebView2CapturePreviewImageFormat.Jpeg, ms);
                // распаковка в стороне, чтобы щелчок по вкладке не подлагивал
                var b = await Task.Run(() =>
                {
                    ms.Position = 0;
                    var picture = new BitmapImage();
                    picture.BeginInit(); picture.CacheOption = BitmapCacheOption.OnLoad; picture.StreamSource = ms; picture.EndInit(); picture.Freeze();
                    return picture;
                });
                t.Preview = b;
            }
            catch (Exception) { }
        }

        // ---------------------------------------------------------------- navigation

        internal static string Resolve(string text)
        {
            text = text.Trim();
            if (text.Length == 0) return null;
            if (text.StartsWith("http://") || text.StartsWith("https://") || text.StartsWith("file:") || text.StartsWith("about:") || text.StartsWith("edge:") || text.StartsWith("chrome-extension:")) return text;
            if (!text.Contains(" ") && (text.Contains(".") || text.StartsWith("localhost"))) return "https://" + text;
            return Store.Engine.Query + Uri.EscapeDataString(text);
        }

        internal void Go(string url)
        {
            if (url == null) return;
            var t = current;
            var fromStart = t.StartPage;
            if (fromStart && t.Home)
            {
                // «Избранное» не заменяем: сайт открывается в новой вкладке
                t = NewTab(url, true, null, false, true);
            }
            else
            {
                if (fromStart) t.Veiled = true;
                t.StartPage = false;
                t.Url = url;
                if (t.Core != null) t.Core.Navigate(url); else t.Pending = url;
                Select(t);
            }
            if (fromStart) Veil(t);
            t.View.Focus();
        }

        internal void Home() { current.StartPage = true; current.Url = ""; current.Title = "Избранное"; current.Favicon = null; Select(current); }

        void Zoom(double factor)
        {
            if (current.StartPage) return;
            current.View.ZoomFactor = factor == 0 ? 1 : Math.Max(0.5, Math.Min(3, current.View.ZoomFactor * factor));
        }

        void Reload()
        {
            if (current.StartPage || current.Core == null) return;
            if (current.Loading) current.Core.Stop(); else current.Core.Reload();
        }

        // ---------------------------------------------------------------- keyboard

        void OnKey(object sender, KeyEventArgs e)
        {
            var m = Keyboard.Modifiers;
            bool ctrl = (m & ModifierKeys.Control) != 0, shift = (m & ModifierKeys.Shift) != 0, alt = (m & ModifierKeys.Alt) != 0;
            var k = e.Key == Key.System ? e.SystemKey : e.Key;
            Action run = null;
            if (ctrl && !alt)
            {
                if (k == Key.T) run = shift ? (Action)Reopen : () => NewTab(null, true);
                else if (k == Key.W) run = shift ? (Action)Close : CloseKey;
                else if (k == Key.N) run = () => new BrowserWindow(shift).Show();
                else if (k == Key.L) run = shift ? (Action)ToggleSidebar : FocusAddress;
                else if (k == Key.R) run = shift ? (Action)ToggleReader : Reload;
                else if (k == Key.D && !shift) run = AddFavorite;
                else if (k == Key.Y || k == Key.H) run = () => ShowSidebar(true);
                else if (k == Key.B && shift) run = ToggleFavoritesBar;
                else if (k == Key.OemPipe || k == Key.OemBackslash) run = ToggleOverview;
                else if (k == Key.J) run = ShowDownloads;
                else if (k == Key.Tab) run = () => Step(shift ? -1 : 1);
                else if (k == Key.OemPlus || k == Key.Add) run = () => Zoom(1.1);
                else if (k == Key.OemMinus || k == Key.Subtract) run = () => Zoom(1 / 1.1);
                else if (k == Key.D0) run = () => Zoom(0);
                else if (k == Key.F) run = ShowFind;
                else if (k == Key.G && findBar.Visibility == Visibility.Visible) run = () => Find(shift);
                else if (k == Key.OemComma) run = () => Prefs.Show(this);
                else if (k >= Key.D1 && k <= Key.D9 && !Store.Data.NoNumberKeys) run = () => { int i = k - Key.D1; if (i < tabs.Count) Select(tabs[i]); };
                else if (k == Key.OemOpenBrackets) run = () => current.Core?.GoBack();
                else if (k == Key.OemCloseBrackets) run = () => current.Core?.GoForward();
            }
            else if (k == Key.F5) run = Reload;
            else if (k == Key.F11 || (k == Key.Escape && keyFull && findBar.Visibility != Visibility.Visible)) run = ToggleFullScreen;
            else if (k == Key.Escape && findBar.Visibility == Visibility.Visible) run = HideFind;
            if (run == null) return;
            e.Handled = true;
            Dispatcher.BeginInvoke(DispatcherPriority.Normal, run);
        }
    }
}
