using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Shell;
using System.Windows.Threading;
using Microsoft.Web.WebView2.Core;
using Microsoft.Web.WebView2.Wpf;

namespace MacSafari
{
    public partial class BrowserWindow
    {
        internal TextBox address;
        TextBlock shown;
        Border field, progress;
        Button reload;
        Image lockIcon, magnifier;
        internal Popup suggestions;
        readonly StackPanel suggestionList = new StackPanel();
        List<Link> found = new List<Link>();
        int chosen = -1;
        readonly List<CoreWebView2DownloadOperation> downloads = new List<CoreWebView2DownloadOperation>();

        void BuildToolbar()
        {
            var left = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Left };
            left.Children.Add(Ui.TrafficLights(this));
            back.Margin = new Thickness(12, 0, 1, 0);
            left.Children.Add(back); left.Children.Add(forward);
            side.Margin = new Thickness(8, 0, 0, 0);
            left.Children.Add(side);

            var right = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right, Margin = new Thickness(0, 0, 8, 0) };
            foreach (var b in new[] { downloadsButton, keyButton, share, grid }) { b.Margin = new Thickness(8, 0, 0, 0); right.Children.Add(b); }

            address = new TextBox { BorderThickness = new Thickness(0), Background = Brushes.Transparent, FontSize = 13, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(22, 0, 22, 0), Opacity = 0 };
            shown = Ui.Text("", 13);
            shown.HorizontalAlignment = HorizontalAlignment.Center;
            shown.Margin = new Thickness(24, 0, 24, 0);
            shown.IsHitTestVisible = false;
            progress = new Border { Height = 2, Background = Ui.Rgb(0xFF3B97FC), VerticalAlignment = VerticalAlignment.Bottom, HorizontalAlignment = HorizontalAlignment.Left, IsHitTestVisible = false };
            lockIcon = Ui.Icon("SmartSearchFieldLock", 0.5); lockIcon.Width = 8; lockIcon.Height = 10;
            lockIcon.HorizontalAlignment = HorizontalAlignment.Left;
            magnifier = Ui.Icon("SearchMagGlassTemplate", 0.45);
            magnifier.HorizontalAlignment = HorizontalAlignment.Left; magnifier.Margin = new Thickness(6, 0, 0, 0);
            reload = Ui.Button(Ui.Icon("RefreshButton", 0.65), 20, Reload, null, true);
            reload.Height = 18; reload.HorizontalAlignment = HorizontalAlignment.Right; reload.Margin = new Thickness(0, 0, 2, 0);
            var inner = new Grid();
            inner.Children.Add(progress); inner.Children.Add(shown); inner.Children.Add(address);
            inner.Children.Add(magnifier); inner.Children.Add(reload);
            field = new Border { Child = inner, Height = 22, CornerRadius = new CornerRadius(4), Background = Brushes.White, BorderBrush = Ui.Rgb(0x30000000), BorderThickness = new Thickness(0.5, 0.5, 0.5, 1), ClipToBounds = true };
            WindowChrome.SetIsHitTestVisibleInChrome(field, true);

            field.PreviewMouseLeftButtonDown += (s, e) => { if (!address.IsKeyboardFocused && !(e.OriginalSource is DependencyObject d && IsInside(d, reload))) { e.Handled = true; FocusAddress(); } };
            address.GotKeyboardFocus += (s, e) => { StartEditing(); };
            address.LostKeyboardFocus += (s, e) => { suggestions.IsOpen = false; Refresh(current); };
            address.TextChanged += (s, e) => { if (address.IsKeyboardFocused) Suggest(); };
            address.PreviewKeyDown += AddressKey;

            suggestions = new Popup
            {
                PlacementTarget = field, Placement = PlacementMode.Bottom, StaysOpen = true, AllowsTransparency = true, VerticalOffset = 2,
                Child = new Border { Background = Ui.Rgb(0xFFF6F5F6), CornerRadius = new CornerRadius(6), BorderBrush = Ui.Rgb(0x40000000), BorderThickness = new Thickness(0.5), Padding = new Thickness(0, 4, 0, 4), Child = suggestionList }
            };
            field.Child = inner;

            toolbar.Children.Add(left);
            toolbar.Children.Add(field);
            toolbar.Children.Add(right);
            // the field stays in the middle of the window and gives way to the buttons when it is narrow
            toolbar.SizeChanged += (s, e) =>
            {
                double w = toolbar.ActualWidth, width = Math.Max(120, Math.Min(w * 0.46, w - 2 * 185));
                field.Width = width;
            };
        }

        static bool IsInside(DependencyObject d, DependencyObject parent)
        {
            while (d != null) { if (d == parent) return true; d = d is Visual ? VisualTreeHelper.GetParent(d) : null; }
            return false;
        }

        internal void FocusAddress()
        {
            if (current == null || !IsLoaded) return;
            Activate();
            address.Focus();
            Keyboard.Focus(address);
            StartEditing();
        }

        void StartEditing()
        {
            address.Opacity = 1;
            shown.Visibility = Visibility.Hidden;
            magnifier.Visibility = Visibility.Visible;
            var url = current.StartPage ? "" : current.Url;
            if (address.Text != url) address.Text = url;
            suggestions.IsOpen = false;
            address.SelectAll();
        }

        void Suggest()
        {
            var q = address.Text.Trim();
            chosen = -1;
            found = q.Length == 0 || q == current.Url ? new List<Link>()
                : Store.Data.Favorites.Concat(Store.Data.History)
                    .Where(l => l.Url.IndexOf(q, StringComparison.OrdinalIgnoreCase) >= 0 || (l.Title ?? "").IndexOf(q, StringComparison.CurrentCultureIgnoreCase) >= 0)
                    .GroupBy(l => l.Url).Select(g => g.First()).Take(6).ToList();
            suggestions.IsOpen = q.Length > 0 && q != current.Url;
            if (suggestions.IsOpen) FillSuggestions();
        }

        void FillSuggestions()
        {
            suggestionList.Children.Clear();
            suggestionList.Width = field.ActualWidth;
            void Row(string text, string detail, int index, Action run)
            {
                var p = new StackPanel { Orientation = Orientation.Horizontal, Margin = new Thickness(10, 0, 10, 0) };
                var sel = index == chosen;
                p.Children.Add(Ui.Text(text, 13, sel ? Brushes.White : null));
                if (detail != null) p.Children.Add(Ui.Text("  — " + detail, 11, sel ? Brushes.White : Ui.Rgb(0x80000000)));
                var row = new Border { Height = 22, Child = p, Background = sel ? Ui.Rgb(0xFF0A64E1) : Brushes.Transparent };
                row.PreviewMouseLeftButtonDown += (s, e) => { e.Handled = true; suggestions.IsOpen = false; run(); };
                suggestionList.Children.Add(row);
            }
            Row(address.Text.Trim(), "Поиск Google", -1, () => Go("https://www.google.com/search?q=" + Uri.EscapeDataString(address.Text.Trim())));
            for (int i = 0; i < found.Count; i++) { var l = found[i]; Row(l.Title, l.Url, i, () => Go(l.Url)); }
        }

        void AddressKey(object sender, KeyEventArgs e)
        {
            if (e.Key == Key.Down || e.Key == Key.Up)
            {
                e.Handled = true;
                chosen = Math.Max(-1, Math.Min(found.Count - 1, chosen + (e.Key == Key.Down ? 1 : -1)));
                if (suggestions.IsOpen) FillSuggestions();
            }
            else if (e.Key == Key.Enter)
            {
                e.Handled = true;
                suggestions.IsOpen = false;
                Go(chosen >= 0 ? found[chosen].Url : Resolve(address.Text));
            }
            else if (e.Key == Key.Escape)
            {
                e.Handled = true;
                suggestions.IsOpen = false;
                if (!current.StartPage) current.View.Focus(); else address.Text = "";
            }
        }

        static string Host(string url)
        {
            if (!Uri.TryCreate(url, UriKind.Absolute, out var u) || u.Host.Length == 0) return url;
            return u.Host.StartsWith("www.") ? u.Host.Substring(4) : u.Host;
        }

        void Refresh(Tab t)
        {
            UpdateTabs();
            if (t != current || t == null) return;
            var editing = address.IsKeyboardFocused;
            if (!editing)
            {
                address.Opacity = 0;
                shown.Visibility = Visibility.Visible;
                magnifier.Visibility = t.StartPage ? Visibility.Visible : Visibility.Collapsed;
                shown.Inlines.Clear();
                if (t.StartPage) { shown.Text = "Выполните поиск или введите имя сайта"; shown.Foreground = Ui.Rgb(0x66000000); }
                else
                {
                    shown.Foreground = Ui.Rgb(0xD8000000);
                    if (t.Url.StartsWith("https:"))
                    {
                        var i = Ui.Icon("SmartSearchFieldLock", 0.5); i.Width = 8; i.Height = 10; i.Margin = new Thickness(0, 0, 4, 0);
                        shown.Inlines.Add(new System.Windows.Documents.InlineUIContainer(i));
                    }
                    shown.Inlines.Add(Host(t.Url));
                }
            }
            progress.Width = t.Loading ? field.ActualWidth * t.Progress : 0;
            reload.Visibility = t.StartPage ? Visibility.Collapsed : Visibility.Visible;
            ((Image)reload.Content).Source = Ui.Image(t.Loading ? "StopButton" : "RefreshButton");
            back.IsEnabled = !t.StartPage && t.Core != null && t.Core.CanGoBack;
            forward.IsEnabled = !t.StartPage && t.Core != null && t.Core.CanGoForward;
            t.View.Visibility = !t.StartPage && overview.Visibility != Visibility.Visible ? Visibility.Visible : Visibility.Hidden;
            startPage.Visibility = t.StartPage && overview.Visibility != Visibility.Visible ? Visibility.Visible : Visibility.Collapsed;
            if (t.StartPage) FillStartPage();
            Title = t.StartPage ? "Safari" : t.Title;
        }

        void Paint()
        {
            var on = IsActive;
            var bar = (Border)toolbar.Parent;
            bar.Background = isPrivate ? Ui.Rgb(0xFF4A484A) : on ? new LinearGradientBrush(Color.FromRgb(0xE9, 0xE7, 0xE9), Color.FromRgb(0xD4, 0xD2, 0xD4), 90) : (Brush)Ui.Rgb(0xFFF6F6F6);
            favBarBorder.Background = on ? Ui.Rgb(0xFFD4D2D4) : Ui.Rgb(0xFFF6F6F6);
            tabBarBorder.Background = on ? Ui.Rgb(0xFFBEBCBE) : Ui.Rgb(0xFFE3E3E3);
            UpdateTabs();
        }

        // ---------------------------------------------------------------- tab bar

        void UpdateTabs()
        {
            if (current == null) return;
            var visible = tabs.Count > 1 || Store.Data.AlwaysTabBar;
            tabBarBorder.Visibility = visible ? Visibility.Visible : Visibility.Collapsed;
            favBarBorder.Visibility = Store.Data.FavoritesBar ? Visibility.Visible : Visibility.Collapsed;
            tabStrip.Children.Clear();
            tabStrip.ColumnDefinitions.Clear();
            for (int i = 0; i < tabs.Count; i++)
            {
                var t = tabs[i];
                tabStrip.ColumnDefinitions.Add(new ColumnDefinition { Width = t.Pinned ? new GridLength(34) : new GridLength(1, GridUnitType.Star) });
                var on = t == current;
                var cell = new Grid();
                var label = Ui.Text(t.Pinned ? Host(t.Url).Substring(0, 1).ToUpper() : t.Title, 11, Ui.Rgb(on ? 0xD8000000 : 0x99000000));
                label.HorizontalAlignment = HorizontalAlignment.Center;
                label.Margin = new Thickness(t.Pinned ? 0 : 22, 0, t.Pinned ? 0 : 22, 0);
                cell.Children.Add(label);
                var close = Ui.Button(Ui.Icon("TabCloseButton", 0.6), 16, () => CloseTab(t), null, true);
                close.Height = 16; close.HorizontalAlignment = HorizontalAlignment.Left; close.Margin = new Thickness(4, 0, 0, 0);
                close.Visibility = Visibility.Hidden;
                if (!t.Pinned) cell.Children.Add(close);
                if (t.Core != null && (t.Core.IsDocumentPlayingAudio || t.Core.IsMuted) && !t.Pinned)
                {
                    var sound = Ui.Button(Ui.Text(t.Core.IsMuted ? "🔇" : "🔊", 10), 18, () => t.Core.IsMuted = !t.Core.IsMuted, null, true);
                    sound.Height = 16; sound.HorizontalAlignment = HorizontalAlignment.Right; sound.Margin = new Thickness(0, 0, 4, 0);
                    cell.Children.Add(sound);
                }
                var tab = new Border
                {
                    Child = cell, BorderThickness = new Thickness(i == 0 ? 0 : 1, 0, 0, 0), BorderBrush = Ui.Rgb(0xFFA9A7A9), ToolTip = t.Title,
                    Background = !IsActive ? Ui.Rgb(on ? 0xFFF6F6F6 : 0xFFE3E3E3) : Ui.Rgb(on ? 0xFFD4D2D4 : 0xFFBEBCBE)
                };
                WindowChrome.SetIsHitTestVisibleInChrome(tab, true);
                tab.MouseEnter += (s, e) => close.Visibility = Visibility.Visible;
                tab.MouseLeave += (s, e) => close.Visibility = Visibility.Hidden;
                tab.MouseLeftButtonDown += (s, e) => Select(t);
                tab.MouseDown += (s, e) => { if (e.ChangedButton == MouseButton.Middle) CloseTab(t); };
                var menu = Ui.Menu(
                    ("Новая вкладка", () => NewTab(null, true)),
                    null,
                    ("Закрыть вкладку", () => CloseTab(t)),
                    ("Закрыть другие вкладки", () => { foreach (var x in tabs.Where(x => x != t && !x.Pinned).ToList()) CloseTab(x); }),
                    null,
                    (t.Pinned ? "Открепить вкладку" : "Закрепить вкладку", () => TogglePin(t)),
                    ("Дублировать вкладку", () => NewTab(t.StartPage ? null : t.Url, true, t)));
                tab.ContextMenu = menu;
                Grid.SetColumn(tab, i);
                tabStrip.Children.Add(tab);
            }
        }

        // ---------------------------------------------------------------- start page, favorites, sidebar, overview

        FrameworkElement Tile(Link l)
        {
            var letter = Ui.Text(string.IsNullOrEmpty(l.Title) ? "•" : l.Title.Substring(0, 1).ToUpper(), 30, Brushes.White);
            letter.HorizontalAlignment = HorizontalAlignment.Center;
            var hues = new uint[] { 0xFF8E8E93, 0xFF4A90D9, 0xFFD9534F, 0xFF5CB85C, 0xFFF0AD4E, 0xFF7B68C8 };
            var box = new Border { Width = 64, Height = 64, CornerRadius = new CornerRadius(10), Background = Ui.Rgb(hues[(l.Url.GetHashCode() & 0x7FFFFFFF) % hues.Length]), Child = letter };
            var name = Ui.Text(l.Title, 11);
            name.HorizontalAlignment = HorizontalAlignment.Center;
            var p = new StackPanel { Width = 96, Margin = new Thickness(8, 0, 8, 16), Background = Brushes.Transparent, ToolTip = l.Url };
            p.Children.Add(box); name.Margin = new Thickness(0, 6, 0, 0); p.Children.Add(name);
            p.MouseLeftButtonUp += (s, e) => Go(l.Url);
            p.ContextMenu = Ui.Menu(("Открыть в новой вкладке", () => NewTab(l.Url, true)),
                Store.Data.Favorites.Contains(l) ? ("Удалить", (Action)(() => { Store.Data.Favorites.Remove(l); Store.Save(); UpdateFavorites(); FillStartPage(); })) : (((string, Action)?)null));
            return p;
        }

        void FillStartPage()
        {
            var page = new StackPanel { MaxWidth = 700, Margin = new Thickness(20, 40, 20, 20), HorizontalAlignment = HorizontalAlignment.Center };
            void Section(string title, IEnumerable<Link> links)
            {
                var list = links.Take(18).ToList();
                if (list.Count == 0) return;
                var h = Ui.Text(title, 17, null, true);
                h.Margin = new Thickness(8, 0, 0, 14);
                page.Children.Add(h);
                var wrap = new WrapPanel { Width = 672, Margin = new Thickness(0, 0, 0, 12) };
                foreach (var l in list) wrap.Children.Add(Tile(l));
                page.Children.Add(wrap);
            }
            if (isPrivate)
            {
                var h = Ui.Text("Частный доступ включён", 17, null, true);
                h.Margin = new Thickness(8, 0, 0, 14);
                page.Children.Add(h);
            }
            Section("Избранное", Store.Data.Favorites.Concat(Store.EdgeBookmarks()));
            if (!isPrivate) Section("Часто посещаемые", Store.Data.History.OrderByDescending(x => x.Visits).Take(6));
            startPage.Content = page;
        }

        void AddFavorite()
        {
            if (current.StartPage || Store.Data.Favorites.Any(f => f.Url == current.Url)) return;
            Store.Data.Favorites.Add(new Link { Title = current.Title, Url = current.Url });
            Store.Save();
            UpdateFavorites();
        }

        void UpdateFavorites()
        {
            favBar.Children.Clear();
            foreach (var l in Store.Data.Favorites.Concat(Store.EdgeBookmarks()).Take(30))
            {
                var link = l;
                var b = Ui.Button(Ui.Text(link.Title, 11, Ui.Rgb(0xB0000000)), double.NaN, () => Go(link.Url), link.Url, true);
                b.Height = 18; b.Padding = new Thickness(7, 0, 7, 0);
                favBar.Children.Add(b);
            }
        }

        void ToggleFavoritesBar() { Store.Data.FavoritesBar = !Store.Data.FavoritesBar; Store.Save(); UpdateTabs(); }

        void ToggleSidebar()
        {
            if (sidebar.Visibility == Visibility.Visible) sidebar.Visibility = Visibility.Collapsed;
            else ShowSidebar(false);
        }

        internal void ShowSidebar(bool history)
        {
            sideHistory = history;
            sidebar.Visibility = Visibility.Visible;
            sideList.Children.Clear();
            var head = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Center, Margin = new Thickness(0, 0, 0, 10) };
            var a = Ui.Button(Ui.Text("Закладки", 11), 100, () => ShowSidebar(false));
            var b = Ui.Button(Ui.Text("История", 11), 100, () => ShowSidebar(true));
            (history ? b : a).Background = Ui.Rgb(0xFFC9C7C9);
            head.Children.Add(a); head.Children.Add(b);
            sideList.Children.Add(head);
            foreach (var l in history ? Store.Data.History.Take(200) : Store.Data.Favorites.Concat(Store.EdgeBookmarks()).Take(500))
            {
                var link = l;
                var row = new Border { Background = Brushes.Transparent, Padding = new Thickness(6, 3, 6, 3), CornerRadius = new CornerRadius(4), ToolTip = link.Url, Child = Ui.Text(link.Title, 12) };
                row.MouseEnter += (s, e) => row.Background = Ui.Rgb(0x18000000);
                row.MouseLeave += (s, e) => row.Background = Brushes.Transparent;
                row.MouseLeftButtonUp += (s, e) => Go(link.Url);
                sideList.Children.Add(row);
            }
        }

        internal void ToggleOverview()
        {
            if (overview.Visibility == Visibility.Visible) { Select(current); return; }
            Snapshot(current);
            var wrap = new WrapPanel { Margin = new Thickness(24), HorizontalAlignment = HorizontalAlignment.Center };
            Dispatcher.BeginInvoke(DispatcherPriority.Background, new Action(async () =>
            {
                await System.Threading.Tasks.Task.Delay(120);
                foreach (var t in tabs)
                {
                    var tab = t;
                    var card = new StackPanel { Width = 300, Margin = new Thickness(12), Background = Brushes.Transparent };
                    var title = Ui.Text(tab.Title, 12);
                    title.HorizontalAlignment = HorizontalAlignment.Center; title.Margin = new Thickness(0, 0, 0, 5);
                    card.Children.Add(title);
                    var picture = new Border { Height = 190, Background = Brushes.White, BorderBrush = Ui.Rgb(0x40000000), BorderThickness = new Thickness(1), CornerRadius = new CornerRadius(5) };
                    if (tab.Preview != null && !tab.StartPage) picture.Child = new Image { Source = tab.Preview, Stretch = Stretch.UniformToFill, VerticalAlignment = VerticalAlignment.Top, ClipToBounds = true };
                    card.Children.Add(picture);
                    card.MouseLeftButtonUp += (s, e) => Select(tab);
                    wrap.Children.Add(card);
                }
            }));
            overview.Content = wrap;
            overview.Visibility = Visibility.Visible;
            startPage.Visibility = Visibility.Collapsed;
            // the web view is a separate window and would cover the overview
            Dispatcher.BeginInvoke(DispatcherPriority.Background, new Action(async () =>
            {
                await System.Threading.Tasks.Task.Delay(100);
                if (overview.Visibility == Visibility.Visible) foreach (var t in tabs) t.View.Visibility = Visibility.Hidden;
            }));
        }

        // ---------------------------------------------------------------- share, downloads, passwords

        void ShowShare()
        {
            var url = current.StartPage ? null : current.Url;
            var menu = Ui.Menu(
                ("Скопировать ссылку", url == null ? (Action)null : () => Clipboard.SetText(url)),
                ("Отправить по почте", url == null ? (Action)null : () => Process.Start("mailto:?subject=" + Uri.EscapeDataString(current.Title) + "&body=" + Uri.EscapeDataString(url))),
                ("Добавить в Избранное", url == null ? (Action)null : AddFavorite),
                ("Открыть в Microsoft Edge", url == null ? (Action)null : () => Process.Start("msedge.exe", "\"" + url + "\"")));
            menu.PlacementTarget = share; menu.Placement = PlacementMode.Bottom; menu.IsOpen = true;
        }

        void OnDownload(object sender, CoreWebView2DownloadStartingEventArgs e)
        {
            e.Handled = true; // our own list instead of the Edge one
            downloads.Insert(0, e.DownloadOperation);
            downloadsButton.Visibility = Visibility.Visible;
        }

        void ShowDownloads()
        {
            var menu = downloads.Count == 0 ? Ui.Menu(("Нет загрузок", null)) : Ui.Menu(downloads.Take(15).Select(d =>
            {
                var path = d.ResultFilePath;
                var state = d.State == CoreWebView2DownloadState.Completed ? "" : d.State == CoreWebView2DownloadState.Interrupted ? " — прервано"
                    : d.TotalBytesToReceive > 0 ? $" — {d.BytesReceived * 100 / (long)d.TotalBytesToReceive.Value} %" : " — загружается";
                return ((string, Action)?)(Path.GetFileName(path).Replace("_", "__") + state, () => Process.Start("explorer.exe", "/select,\"" + path + "\""));
            }).ToArray());
            menu.PlacementTarget = downloadsButton.Visibility == Visibility.Visible ? downloadsButton : (UIElement)grid;
            menu.Placement = PlacementMode.Bottom; menu.IsOpen = true;
        }

        async void ShowPasswords()
        {
            if (ICloud.PopupUrl == null) return;
            var view = new WebView2();
            var popup = new Popup
            {
                PlacementTarget = keyButton, Placement = PlacementMode.Bottom, StaysOpen = false, VerticalOffset = 4,
                Child = new Border { Width = 360, Height = 440, BorderBrush = Ui.Rgb(0x60000000), BorderThickness = new Thickness(1), Background = Brushes.White, Child = view }
            };
            popup.Closed += (s, e) => view.Dispose();
            popup.IsOpen = true;
            try
            {
                await view.EnsureCoreWebView2Async(await Environment_());
                view.CoreWebView2.WindowCloseRequested += (s, e) => popup.IsOpen = false;
                view.CoreWebView2.Navigate(ICloud.PopupUrl);
            }
            catch (Exception) { popup.IsOpen = false; }
        }
    }
}
