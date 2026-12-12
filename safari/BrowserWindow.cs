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
            CoreWebView2Environment.CreateAsync(null, ProfileDir, new CoreWebView2EnvironmentOptions { AreBrowserExtensionsEnabled = true }));

        internal static bool Silent;
        readonly bool isPrivate;
        internal readonly List<Tab> tabs = new List<Tab>();
        internal Tab current;
        readonly List<string> closed = new List<string>();

        readonly DockPanel root = new DockPanel();
        readonly Grid toolbar = new Grid { Height = 38 };
        readonly Grid tabBar = new Grid { Height = 25 };
        readonly Grid tabStrip = new Grid();
        readonly Border tabBarBorder, favBarBorder, sidebar;
        readonly StackPanel favBar = new StackPanel { Orientation = Orientation.Horizontal, Margin = new Thickness(8, 0, 8, 0) };
        readonly Grid content = new Grid { Background = Brushes.White };
        readonly Grid pages = new Grid();
        internal readonly ScrollViewer startPage = new ScrollViewer { VerticalScrollBarVisibility = ScrollBarVisibility.Auto, Background = Brushes.White };
        internal readonly ScrollViewer overview = new ScrollViewer { VerticalScrollBarVisibility = ScrollBarVisibility.Auto, Visibility = Visibility.Collapsed };
        readonly StackPanel sideList = new StackPanel { Margin = new Thickness(8) };
        readonly Button back, forward, side, share, grid, downloadsButton, keyButton, plus;
        bool sideHistory;

        public BrowserWindow(bool isPrivate = false, string url = null)
        {
            this.isPrivate = isPrivate;
            Title = "Safari";
            Width = 1100; Height = 720; MinWidth = 520; MinHeight = 320;
            WindowStartupLocation = WindowStartupLocation.CenterScreen;
            FontFamily = Ui.Font; UseLayoutRounding = true; SnapsToDevicePixels = true; Background = Brushes.White;
            RenderOptions.SetBitmapScalingMode(this, BitmapScalingMode.HighQuality);
            WindowChrome.SetWindowChrome(this, new WindowChrome { CaptionHeight = 38, ResizeBorderThickness = new Thickness(5), GlassFrameThickness = new Thickness(0, 0, 0, 1), CornerRadius = new CornerRadius(0), UseAeroCaptionButtons = false });

            back = Ui.Button(Ui.Icon("GoLeft", 0.75), 29, () => current?.Core?.GoBack(), "Назад");
            forward = Ui.Button(Ui.Icon("GoRight", 0.75), 29, () => current?.Core?.GoForward(), "Вперёд");
            side = Ui.Button(Ui.Glyph("M0.5,0.5 H14.5 V11.5 H0.5 Z M5.5,0.5 V11.5 M2,3 H4 M2,5 H4 M2,7 H4"), 32, ToggleSidebar, "Боковое меню");
            share = Ui.Button(Ui.Glyph("M3.5,4.5 H0.5 V15.5 H11.5 V4.5 H8.5 M6,10 V0.8 M3,3.5 L6,0.5 L9,3.5"), 32, ShowShare, "Поделиться");
            grid = Ui.Button(Ui.Icon("ToolbarButtonTabOverviewTemplate"), 32, ToggleOverview, "Все вкладки");
            downloadsButton = Ui.Button(Ui.Glyph("M8,0.5 a7.5,7.5 0 1,0 0.01,0 Z M8,4 V11 M5,8.5 L8,11.5 L11,8.5"), 30, ShowDownloads, "Загрузки");
            downloadsButton.Visibility = Visibility.Collapsed;
            keyButton = Ui.Button(Ui.Glyph("M4.5,3.5 a3,3 0 1,0 0.01,0 Z M7.5,6.5 H15 V9.5 M12,6.5 V8.5"), 30, ShowPasswords, "Пароли iCloud");
            keyButton.Visibility = Visibility.Collapsed;
            plus = Ui.Button(Ui.Glyph("M0,5.5 H11 M5.5,0 V11"), 26, () => NewTab(null, true), "Новая вкладка", true);

            BuildToolbar();
            var toolbarBorder = new Border { Child = toolbar };
            DockPanel.SetDock(toolbarBorder, Dock.Top);
            root.Children.Add(toolbarBorder);

            favBarBorder = new Border { Height = 22, Child = favBar, BorderThickness = new Thickness(0, 0, 0, 1), BorderBrush = Ui.Rgb(0xFFBFBDBF) };
            DockPanel.SetDock(favBarBorder, Dock.Top);
            root.Children.Add(favBarBorder);

            tabBar.ColumnDefinitions.Add(new ColumnDefinition());
            tabBar.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(26) });
            tabBar.Children.Add(tabStrip);
            Grid.SetColumn(plus, 1); plus.Height = 24; tabBar.Children.Add(plus);
            tabBarBorder = new Border { Child = tabBar, BorderThickness = new Thickness(0, 1, 0, 1), BorderBrush = Ui.Rgb(0xFFB4B2B4), Background = Ui.Rgb(0xFFBEBCBE) };
            DockPanel.SetDock(tabBarBorder, Dock.Top);
            root.Children.Add(tabBarBorder);

            sidebar = new Border
            {
                Width = 300, Visibility = Visibility.Collapsed, BorderThickness = new Thickness(0, 0, 1, 0), BorderBrush = Ui.Rgb(0xFFD0D0D0), Background = Ui.Rgb(0xFFF1F0F1),
                Child = new ScrollViewer { Content = sideList, VerticalScrollBarVisibility = ScrollBarVisibility.Auto }
            };
            DockPanel.SetDock(sidebar, Dock.Left);
            root.Children.Add(sidebar);

            overview.Background = Ui.Rgb(0xFFDCDADC);
            content.Children.Add(pages);
            content.Children.Add(startPage);
            content.Children.Add(overview);
            root.Children.Add(content);
            Content = root;

            Activated += (s, e) => Paint();
            Deactivated += (s, e) => Paint();
            StateChanged += (s, e) => root.Margin = new Thickness(WindowState == WindowState.Maximized ? 7 : 0);
            PreviewKeyDown += OnKey;
            Loaded += (s, e) => Dispatcher.BeginInvoke(DispatcherPriority.Background, new Action(() => started.TrySetResult(true)));
            SourceInitialized += (s, e) => BuildNativeMenu(new System.Windows.Interop.WindowInteropHelper(this).Handle);
            Closed += (s, e) => { Store.Save(); foreach (var t in tabs) t.View.Dispose(); };

            if (!isPrivate && url == null)
                foreach (var pinned in Store.Data.Pinned.ToList()) { var p = NewTab(pinned, false); p.Pinned = true; }
            NewTab(url, true);
            Paint();
            UpdateFavorites();
        }

        // ---------------------------------------------------------------- tabs

        internal Tab NewTab(string url, bool select, Tab parent = null)
        {
            var t = new Tab { Parent = parent, View = new WebView2 { Visibility = Visibility.Hidden } };
            if (isPrivate) t.View.CreationProperties = new CoreWebView2CreationProperties { UserDataFolder = ProfileDir + "-private", IsInPrivateModeEnabled = true };
            if (url != null) { t.StartPage = false; t.Url = url; t.Title = url; t.Pending = url; }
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
            c.NavigationStarting += (s, e) => { t.Loading = true; t.Progress = 0.15; t.StartPage = false; if (!e.Uri.StartsWith("data:")) t.Url = e.Uri; Refresh(t); };
            c.ContentLoading += (s, e) => { t.Progress = 0.6; Refresh(t); };
            c.DOMContentLoaded += (s, e) => { t.Progress = 0.85; Refresh(t); };
            c.NavigationCompleted += (s, e) =>
            {
                t.Loading = false; t.Progress = 0;
                if (e.IsSuccess && !isPrivate) Store.Visit(c.Source, c.DocumentTitle);
                Refresh(t);
                if (t == current) Snapshot(t);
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
            c.DownloadStarting += OnDownload;
            if (!isPrivate)
            {
                await ICloud.Load(c.Profile);
                keyButton.Visibility = ICloud.PopupUrl != null ? Visibility.Visible : Visibility.Collapsed;
            }
            if (t.Pending != null) { c.Navigate(t.Pending); t.Pending = null; }
        }

        internal void Select(Tab t)
        {
            if (current != null && current != t) Snapshot(current);
            current = t;
            if (address.IsKeyboardFocused) { suggestions.IsOpen = false; Keyboard.ClearFocus(); }
            overview.Visibility = Visibility.Collapsed;
            foreach (var x in tabs) x.View.Visibility = x == t && !t.StartPage ? Visibility.Visible : Visibility.Hidden;
            Refresh(t);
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
            if (wasCurrent) { current = null; Select(next); }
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

        void SavePinned()
        {
            if (isPrivate) return;
            Store.Data.Pinned = tabs.Where(x => x.Pinned && !x.StartPage).Select(x => x.Url).ToList();
            Store.Save();
        }

        void Step(int d) => Select(tabs[(tabs.IndexOf(current) + d + tabs.Count) % tabs.Count]);

        async void Snapshot(Tab t)
        {
            if (t.StartPage || t.Core == null || t.View.Visibility != Visibility.Visible) return;
            try
            {
                var ms = new MemoryStream();
                await t.Core.CapturePreviewAsync(CoreWebView2CapturePreviewImageFormat.Jpeg, ms);
                ms.Position = 0;
                var b = new BitmapImage();
                b.BeginInit(); b.CacheOption = BitmapCacheOption.OnLoad; b.DecodePixelWidth = 480; b.StreamSource = ms; b.EndInit(); b.Freeze();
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
            return "https://www.google.com/search?q=" + Uri.EscapeDataString(text);
        }

        internal void Go(string url)
        {
            if (url == null) return;
            var t = current;
            t.StartPage = false;
            t.Url = url;
            if (t.Core != null) t.Core.Navigate(url); else t.Pending = url;
            Select(t);
            t.View.Focus();
        }

        void Home() { current.StartPage = true; current.Url = ""; current.Title = "Начальная страница"; Select(current); }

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
                else if (k == Key.R && !shift) run = Reload;
                else if (k == Key.D && !shift) run = AddFavorite;
                else if (k == Key.Y || k == Key.H) run = () => ShowSidebar(true);
                else if (k == Key.B && shift) run = ToggleFavoritesBar;
                else if (k == Key.OemPipe || k == Key.OemBackslash) run = ToggleOverview;
                else if (k == Key.J) run = ShowDownloads;
                else if (k == Key.Tab) run = () => Step(shift ? -1 : 1);
                else if (k == Key.OemPlus || k == Key.Add) run = () => Zoom(1.1);
                else if (k == Key.OemMinus || k == Key.Subtract) run = () => Zoom(1 / 1.1);
                else if (k == Key.D0) run = () => Zoom(0);
                else if (k >= Key.D1 && k <= Key.D9) run = () => { int i = k - Key.D1; if (i < tabs.Count) Select(tabs[i]); };
                else if (k == Key.OemOpenBrackets) run = () => current.Core?.GoBack();
                else if (k == Key.OemCloseBrackets) run = () => current.Core?.GoForward();
            }
            else if (k == Key.F5) run = Reload;
            if (run == null) return;
            e.Handled = true;
            Dispatcher.BeginInvoke(DispatcherPriority.Normal, run);
        }
    }
}
