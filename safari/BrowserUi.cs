using System;
using System.Collections.Generic;
using System.Diagnostics;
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
        const string Placeholder = "Поиск или имя веб-сайта";
        internal TextBox address;
        StackPanel shown;
        Grid field;
        Slice fieldBack;
        Border ring, progress;
        Grid progressClip;
        MacButton reload, sound, reader;
        Image magnifier;

        // частное окно в Safari отличается тёмной адресной строкой с белым текстом
        string FieldArt(string state) => (isPrivate ? "field_private_" : "field_") + state;
        Image FieldIcon(Image icon) => isPrivate ? Ui.White(icon) : icon;
        internal Popup suggestions;
        readonly StackPanel suggestionList = new StackPanel();
        List<Link> found = new List<Link>();
        int chosen = -1;
        readonly TranslateTransform slide = new TranslateTransform();
        StackPanel rightButtons;

        void BuildToolbar()
        {
            var left = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Left };
            left.Children.Add(Ui.TrafficLights(this));
            back.Margin = new Thickness(5, 0, 1, 0);
            left.Children.Add(back); left.Children.Add(forward);
            side.Margin = new Thickness(9, 0, 0, 0);
            left.Children.Add(side);
            keyButton.Margin = new Thickness(8, 0, 0, 0);
            left.Children.Add(keyButton);
            left.Children.Add(extensionButtons);

            rightButtons = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right };
            foreach (var b in new[] { downloadsButton, share, grid }) { b.Margin = new Thickness(8, 0, 0, 0); rightButtons.Children.Add(b); }

            address = new TextBox { BorderThickness = new Thickness(0), Background = Brushes.Transparent, FontSize = 13, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(20, 0, 22, 0), Opacity = 0, Padding = new Thickness(0), RenderTransform = slide };
            var hint = Ui.Text(Placeholder, 13, isPrivate ? Ui.Rgb(0x99FFFFFF) : Ui.Tertiary);
            address.Foreground = Ui.Rgb(0xFF4C4C4C);
            if (isPrivate) address.Foreground = address.CaretBrush = Brushes.White;
            hint.Margin = new Thickness(22, 0, 0, 0); hint.IsHitTestVisible = false; hint.Visibility = Visibility.Collapsed;
            address.TextChanged += (s, e) => hint.Visibility = address.IsKeyboardFocused && address.Text.Length == 0 ? Visibility.Visible : Visibility.Collapsed;
            address.IsKeyboardFocusedChanged += (s, e) => hint.Visibility = address.IsKeyboardFocused && address.Text.Length == 0 ? Visibility.Visible : Visibility.Collapsed;

            shown = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(24, 0, 24, 0), IsHitTestVisible = false };

            progress = new Border { Height = 2, Background = Ui.Rgb(0xFF3B99FC), VerticalAlignment = VerticalAlignment.Bottom, HorizontalAlignment = HorizontalAlignment.Left, Width = 0 };
            progressClip = new Grid { IsHitTestVisible = false, ClipToBounds = true, Margin = new Thickness(1, 1, 1, 0) };
            progressClip.Children.Add(progress);

            magnifier = FieldIcon(Ui.Icon("SearchMagGlassTemplate", 0.35));
            magnifier.Width = 11; magnifier.Height = 11;
            magnifier.HorizontalAlignment = HorizontalAlignment.Left; magnifier.Margin = new Thickness(6, 0, 0, 0);

            var readerIcon = FieldIcon(Ui.Icon("SmartSearchFieldReader", 0.75));
            reader = Ui.Button(readerIcon, 22, ToggleReader, "Показать режим Reader", true);
            reader.Height = 18; reader.HorizontalAlignment = HorizontalAlignment.Left; reader.Margin = new Thickness(2, 0, 0, 0); reader.Visibility = Visibility.Collapsed;

            reload = Ui.Button(Ui.Icon("RefreshButton", 0.5), 18, Reload, null, true);
            reload.Height = 18; reload.HorizontalAlignment = HorizontalAlignment.Right; reload.Margin = new Thickness(0, 0, 3, 0);
            sound = Ui.Button(null, 20, () => { if (current?.Core != null) current.Core.IsMuted = !current.Core.IsMuted; }, "Выключить звук", true);
            sound.Height = 18; sound.HorizontalAlignment = HorizontalAlignment.Right; sound.Margin = new Thickness(0, 0, 23, 0); sound.Visibility = Visibility.Collapsed;

            fieldBack = new Slice(FieldArt("n"));
            ring = new Border { BorderThickness = new Thickness(3), BorderBrush = Ui.Rgb(0x803B99FC), CornerRadius = new CornerRadius(6), Margin = new Thickness(-3), IsHitTestVisible = false, Opacity = 0 };
            field = new Grid { Height = 22, Width = 343, Background = Brushes.Transparent, HorizontalAlignment = HorizontalAlignment.Left, VerticalAlignment = VerticalAlignment.Center };
            foreach (var e in new UIElement[] { fieldBack, progressClip, shown, hint, address, magnifier, reader, sound, reload, ring }) field.Children.Add(e);
            WindowChrome.SetIsHitTestVisibleInChrome(field, true);

            field.PreviewMouseLeftButtonDown += (s, e) =>
            {
                if (!address.IsKeyboardFocused && !(e.OriginalSource is DependencyObject d && (IsInside(d, reload) || IsInside(d, reader) || IsInside(d, sound)))) { e.Handled = true; FocusAddress(); }
            };
            address.GotKeyboardFocus += (s, e) => StartEditing();
            address.LostKeyboardFocus += (s, e) => { suggestions.IsOpen = false; Anim.To(ring, OpacityProperty, 0, 0.15); Refresh(current); };
            address.TextChanged += (s, e) => { if (address.IsKeyboardFocused) Suggest(); };
            address.PreviewKeyDown += AddressKey;

            suggestions = new Popup
            {
                PlacementTarget = field, Placement = PlacementMode.Bottom, StaysOpen = true, AllowsTransparency = true, VerticalOffset = 1, HorizontalOffset = -10,
                Child = new Border
                {
                    Background = Ui.Rgb(0xF7F3F3F3), CornerRadius = new CornerRadius(5), BorderBrush = Ui.Rgb(0x40000000), BorderThickness = new Thickness(0.5), Padding = new Thickness(0, 4, 0, 5), Margin = new Thickness(10, 0, 10, 16), Child = suggestionList,
                    Effect = new System.Windows.Media.Effects.DropShadowEffect { Opacity = 0.3, BlurRadius = 14, ShadowDepth = 4, Direction = 270 }
                }
            };
            suggestions.Opened += (s, e) => Anim.FadeIn(suggestions.Child, 0.12);

            toolbar.Children.Add(left);
            toolbar.Children.Add(field);
            toolbar.Children.Add(rightButtons);
            Grid.SetColumn(newTabButton, 0);
            toolbar.Children.Add(newTabButton);
            toolbar.SizeChanged += (s, e) => PlaceField();
            left.SizeChanged += (s, e) => PlaceField();
            rightButtons.SizeChanged += (s, e) => PlaceField();
        }

        /// <summary>Адресная строка: 41 % ширины окна (не меньше 226), по центру, пока не упрётся в кнопки.</summary>
        void PlaceField()
        {
            double w = toolbar.ActualWidth;
            if (w <= 0) return;
            var left = (StackPanel)toolbar.Children[0];
            double from = left.ActualWidth + 12, to = w - rightButtons.ActualWidth - rightButtons.Margin.Right - 12;
            double width = Math.Max(Math.Min(226, to - from), Math.Min(w * 0.41, to - from));
            width = Math.Max(80, width);
            double x = Math.Max(from, Math.Min((w - width) / 2, to - width));
            field.Width = Math.Round(width);
            field.Margin = new Thickness(Math.Round(x), 0, 0, 0);
        }

        static bool IsInside(DependencyObject d, DependencyObject parent)
        {
            while (d != null) { if (d == parent) return true; d = d is Visual ? VisualTreeHelper.GetParent(d) : LogicalTreeHelper.GetParent(d); }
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
            if (address.Opacity == 1) return;
            var url = current.StartPage ? "" : current.Url;
            // текст из середины «уезжает» к левому краю пружиной (0,43 с; масса 3, жёсткость 1500, затухание 500)
            var from = url.Length == 0 ? 0 : Math.Max(0, shown.TranslatePoint(new Point(), field).X - 20);
            address.Opacity = 1;
            shown.Visibility = Visibility.Hidden;
            magnifier.Visibility = Visibility.Visible;
            reader.Visibility = Visibility.Collapsed;
            fieldBack.Source = FieldArt("focus");
            if (address.Text != url) address.Text = url;
            suggestions.IsOpen = false;
            address.SelectAll();
            // длинный адрес виден с начала, а не с хвоста: прокручиваем, когда поле уже разложено
            Dispatcher.BeginInvoke(System.Windows.Threading.DispatcherPriority.Background, new Action(address.ScrollToHome));
            Anim.To(slide, TranslateTransform.XProperty, 0, 0.43, new Spring(3, 1500, 500, 0.43), from);
            // кольцо фокуса сжимается к полю
            var scale = new ScaleTransform(1, 1);
            ring.RenderTransform = scale; ring.RenderTransformOrigin = new Point(0.5, 0.5);
            Anim.To(scale, ScaleTransform.ScaleXProperty, 1, 0.25, Anim.Out, 1.04);
            Anim.To(scale, ScaleTransform.ScaleYProperty, 1, 0.25, Anim.Out, 1.5);
            Anim.To(ring, OpacityProperty, 1, 0.2);
        }

        void Suggest()
        {
            var q = address.Text.Trim();
            chosen = -1;
            found = q.Length == 0 || q == current.Url ? new List<Link>()
                : Store.Data.Favorites.Concat(Store.Flat(Store.EdgeBookmarks())).Concat(Store.Data.History)
                    .Where(l => l.Url.IndexOf(q, StringComparison.OrdinalIgnoreCase) >= 0 || (l.Title ?? "").IndexOf(q, StringComparison.CurrentCultureIgnoreCase) >= 0)
                    .GroupBy(l => l.Url).Select(g => g.First()).Take(6).ToList();
            suggestions.IsOpen = q.Length > 0 && q != current.Url;
            if (suggestions.IsOpen) FillSuggestions();
        }

        void FillSuggestions()
        {
            suggestionList.Children.Clear();
            suggestionList.Width = field.ActualWidth;
            void Header(string text)
            {
                var h = Ui.Text(text, 11, Ui.Secondary, true);
                h.Margin = new Thickness(10, 3, 10, 2);
                suggestionList.Children.Add(h);
            }
            void Row(string text, string detail, int index, Action run)
            {
                var p = new StackPanel { Orientation = Orientation.Horizontal, Margin = new Thickness(18, 0, 10, 0) };
                var sel = index == chosen;
                p.Children.Add(Ui.Text(text, 13, sel ? Brushes.White : null));
                if (detail != null) p.Children.Add(Ui.Text("  — " + detail, 11, sel ? Brushes.White : Ui.Secondary));
                var row = new Border { Height = 20, Child = p, Background = sel ? Ui.Highlight : Brushes.Transparent };
                row.PreviewMouseLeftButtonDown += (s, e) => { e.Handled = true; suggestions.IsOpen = false; run(); };
                suggestionList.Children.Add(row);
            }
            var engine = Store.Engine;
            Header("Поиск " + engine.Name);
            Row(address.Text.Trim(), null, -1, () => Go(engine.Query + Uri.EscapeDataString(address.Text.Trim())));
            if (found.Count > 0) Header("Закладки и история");
            for (int i = 0; i < found.Count; i++) { var l = found[i]; Row(l.Title, Host(l.Url), i, () => Go(l.Url)); }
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

        internal static string Host(string url)
        {
            if (!Uri.TryCreate(url, UriKind.Absolute, out var u) || u.Host.Length == 0) return url ?? "";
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
                fieldBack.Source = FieldArt(IsActive ? "n" : "off");
                shown.Visibility = Visibility.Visible;
                magnifier.Visibility = t.StartPage ? Visibility.Visible : Visibility.Collapsed;
                shown.Children.Clear();
                if (t.StartPage)
                {
                    shown.HorizontalAlignment = HorizontalAlignment.Left; shown.Margin = new Thickness(22, 0, 0, 0);
                    shown.Children.Add(Ui.Text(Placeholder, 13, isPrivate ? Ui.Rgb(0x99FFFFFF) : Ui.Tertiary));
                }
                else
                {
                    shown.HorizontalAlignment = HorizontalAlignment.Center; shown.Margin = new Thickness(24, 0, 24, 0);
                    if (t.Url.StartsWith("https:"))
                    {
                        var i = FieldIcon(Ui.Icon("SmartSearchFieldLock", 0.35)); i.Width = 8; i.Height = 10; i.Margin = new Thickness(0, 0, 4, 0);
                        shown.Children.Add(i);
                    }
                    var host = Ui.Text(Host(t.Url), 13, isPrivate ? Brushes.White : Ui.Rgb(0xFF4C4C4C));
                    host.MaxWidth = Math.Max(40, field.Width - 80);
                    shown.Children.Add(host);
                }
            }
            SetProgress(t);
            reload.Visibility = t.StartPage ? Visibility.Collapsed : Visibility.Visible;
            reload.SetContent(FieldIcon(Ui.Icon(t.Loading ? "StopButton" : "RefreshButton", 0.5)));
            reader.Visibility = !editing && !t.StartPage && (t.ReaderAvailable || t.ReaderOn) ? Visibility.Visible : Visibility.Collapsed;
            reader.SetContent(t.ReaderOn ? Ui.Tint("SmartSearchFieldReader", Ui.Rgb(0xFF007AFF), 13, 10) : (UIElement)Ui.Icon("SmartSearchFieldReader", 0.75));
            var audio = !t.StartPage && t.Core != null && (t.Core.IsDocumentPlayingAudio || t.Core.IsMuted);
            sound.Visibility = audio ? Visibility.Visible : Visibility.Collapsed;
            if (audio) sound.SetContent(Ui.Tint(t.Core.IsMuted ? "SoundOff" : "SoundOn", t.Core.IsMuted ? Ui.Secondary : Ui.Rgb(0xFF007AFF), 16, 12));
            back.IsEnabled = !t.StartPage && t.Core != null && t.Core.CanGoBack;
            forward.IsEnabled = !t.StartPage && t.Core != null && t.Core.CanGoForward;
            var veiled = t.Veiled && !t.StartPage;
            Park(t, veiled);
            t.View.Visibility = !t.StartPage && !sliding && overview.Visibility != Visibility.Visible ? Visibility.Visible : Visibility.Hidden;
            var wantStart = (t.StartPage || veiled) && overview.Visibility != Visibility.Visible;
            if (dissolve.Tag != null && (dissolve.Tag != t || overview.Visibility == Visibility.Visible)) { dissolve.Visibility = Visibility.Collapsed; dissolve.Tag = null; }
            if (wantStart && startPage.Visibility != Visibility.Visible) { openFolder = null; FillStartPage(); }
            startPage.Visibility = wantStart ? Visibility.Visible : Visibility.Collapsed;
            // под начальной страницей окно полупрозрачно, под сайтом — белое
            content.Background = translucent && (t.StartPage || veiled || overview.Visibility == Visibility.Visible) ? Brushes.Transparent : t.StartPage ? Ui.Rgb(0xFFC6C5C9) : Brushes.White;
            Title = t.StartPage ? "Избранное" : t.Title;
        }

        Tab progressTab;

        /// <summary>Синяя полоса загрузки: плавно растёт, в конце доходит до края и гаснет.</summary>
        void SetProgress(Tab t)
        {
            double full = Math.Max(0, field.Width - 2);
            if (t.Loading)
            {
                progressTab = t;
                var to = full * t.Progress;
                if (Math.Abs(progress.Width - to) < 0.5 && progress.Opacity == 1) return;
                if (progress.Opacity < 1) { Anim.Set(progress, OpacityProperty, 1); Anim.Set(progress, WidthProperty, 0); }
                Anim.To(progress, WidthProperty, to, 0.4, Anim.Out);
            }
            else if (progressTab == t)
            {
                progressTab = null;
                Anim.To(progress, WidthProperty, full, 0.2, Anim.Out, () => Anim.To(progress, OpacityProperty, 0, 0.3));
            }
            else if (progressTab != null) { progressTab = null; Anim.Set(progress, WidthProperty, 0); }
        }

        void Paint()
        {
            var on = IsActive;
            var bar = (Border)toolbar.Parent;
            bar.Background = on ? new LinearGradientBrush(Color.FromRgb(0xEC, 0xEC, 0xEC), Color.FromRgb(0xD4, 0xD4, 0xD4), 90) : (Brush)Ui.Rgb(0xFFF6F6F6);
            favBarBorder.Background = on ? Ui.Rgb(0xFFD4D4D4) : Ui.Rgb(0xFFF6F6F6);
            tabBarBorder.Background = on ? TabStrip.InactiveFill : Ui.Rgb(0xFFE3E3E3);
            if (current != null && !address.IsKeyboardFocused) fieldBack.Source = FieldArt(on ? "n" : "off");
            UpdateTabs();
        }

        // ---------------------------------------------------------------- tab bar

        internal bool tabsAnimate;

        void UpdateTabs()
        {
            if (current == null) return;
            var visible = tabs.Count > 1 || Store.Data.AlwaysTabBar;
            var was = tabBarBorder.Visibility == Visibility.Visible;
            if (visible && !was)
            {
                tabBarBorder.Visibility = Visibility.Visible;
            }
            else if (!visible && was) { tabBarBorder.Visibility = Visibility.Collapsed; tabStrip.Reset(); }
            // с одной вкладкой «+» стоит в правом углу тулбара
            newTabButton.Visibility = visible ? Visibility.Collapsed : Visibility.Visible;
            rightButtons.Margin = new Thickness(0, 0, visible ? 8 : 33, 0);
            favBarBorder.Visibility = Store.Data.FavoritesBar ? Visibility.Visible : Visibility.Collapsed;
            tabStrip.Update(tabsAnimate);
        }

        internal void TabsChanged() => UpdateTabs();

        // ---------------------------------------------------------------- favorites bar, sidebar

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
                MacButton b = null;
                b = Ui.Button(Ui.Text(link.Children == null ? Tiles.Title(link) : Tiles.Title(link) + " ⌄", 11, Ui.Rgb(0xB0000000)), double.NaN, () =>
                {
                    if (link.Children == null) Go(link.Url);
                    else Ui.ShowMenu(Ui.Menu(Store.Flat(link.Children).Take(30).Select(x => ((string, Action)?)(x.Title, () => Go(x.Url))).ToArray()), b);
                }, link.Url, true);
                b.Height = 18; b.Padding = new Thickness(7, 0, 7, 0); b.Margin = new Thickness(0, 0, 1, 0);
                b.MouseEnter += (s, e) => b.Background = Ui.Rgb(0x18000000);
                b.MouseLeave += (s, e) => b.Background = Brushes.Transparent;
                favBar.Children.Add(b);
            }
        }

        void ToggleFavoritesBar()
        {
            Store.Data.FavoritesBar = !Store.Data.FavoritesBar; Store.Save();
            UpdateTabs();
        }

        internal void ToggleSidebar()
        {
            if (sidebar.Visibility == Visibility.Visible) Slide(0, () => sidebar.Visibility = Visibility.Collapsed);
            else ShowSidebar(false);
        }

        bool sliding;

        /// <summary>
        /// Боковое меню выезжает плавно. Живую страницу каждый кадр не пересчитываем (это и даёт рывки):
        /// на время движения вместо неё показывается её снимок.
        /// </summary>
        async void Slide(double width, Action done)
        {
            if (sliding) return;
            sliding = true;
            var from = sidebar.ActualWidth;
            if (width > 0) from = 0;
            var t = current;
            Image still = null;
            var picture = !t.StartPage && t.Core != null && overview.Visibility != Visibility.Visible ? await CaptureAsync(t) : null;
            if (picture != null && t == current)
            {
                still = new Image { Source = picture, Width = content.ActualWidth, Height = content.ActualHeight, Stretch = Stretch.Fill, HorizontalAlignment = HorizontalAlignment.Left, VerticalAlignment = VerticalAlignment.Top };
                content.Children.Insert(1, still);
                t.View.Visibility = Visibility.Hidden;
            }
            Anim.To(sidebar, WidthProperty, width, 0.25, null, () =>
            {
                sliding = false;
                done?.Invoke();
                if (still != null) content.Children.Remove(still);
                Refresh(current);
            }, from);
        }

        async System.Threading.Tasks.Task<ImageSource> CaptureAsync(Tab t, int patience = 400, bool jpeg = false)
        {
            try
            {
                var data = new System.IO.MemoryStream();
                var capture = t.Core.CapturePreviewAsync(jpeg ? Microsoft.Web.WebView2.Core.CoreWebView2CapturePreviewImageFormat.Jpeg : Microsoft.Web.WebView2.Core.CoreWebView2CapturePreviewImageFormat.Png, data);
                if (await System.Threading.Tasks.Task.WhenAny(capture, System.Threading.Tasks.Task.Delay(patience)) != capture) return null;
                await capture;
                data.Position = 0;
                var b = new System.Windows.Media.Imaging.BitmapImage();
                b.BeginInit(); b.CacheOption = System.Windows.Media.Imaging.BitmapCacheOption.OnLoad; b.StreamSource = data; b.EndInit(); b.Freeze();
                return b;
            }
            catch (Exception) { return null; }
        }

        /// <summary>Меню по правой кнопке на пустом месте панели инструментов.</summary>
        internal ContextMenu toolbarMenu;
        void ShowToolbarMenu()
        {
            var items = new List<(string, Action)?>
            {
                ("Настройки…  Ctrl+,", () => Prefs.Show(this)),
                ("Расширения…", () => Prefs.Show(this, 5)),
                null
            };
            // окошки расширений доступны отсюда, когда их кнопки скрыты
            var popups = new List<(string, Action)?>();
            if (!isPrivate && ICloud.PopupUrl != null) popups.Add(("Пароли iCloud", ShowPasswords));
            if (!isPrivate)
                foreach (var x in Extensions.Enabled().Where(x => Extensions.Popups.ContainsKey(x.Id)).Take(6))
                {
                    var url = Extensions.Popups[x.Id];
                    popups.Add((x.Name, () => ShowExtension(field, url)));
                }
            if (popups.Count > 0) { items.AddRange(popups); items.Add(null); }
            items.AddRange(new (string, Action)?[]
            {
                (Store.Data.FavoritesBar ? "Скрыть строку избранного" : "Показать строку избранного", ToggleFavoritesBar),
                (sidebar.Visibility == Visibility.Visible ? "Скрыть боковое меню" : "Показать боковое меню", ToggleSidebar),
                ("Новое частное окно", () => new BrowserWindow(true).Show()),
                ("Показать все вкладки", ToggleOverview),
                ("Показать историю", () => ShowSidebar(true))
            });
            toolbarMenu = Ui.Menu(items.ToArray());
            toolbarMenu.Placement = System.Windows.Controls.Primitives.PlacementMode.MousePoint;
            toolbarMenu.IsOpen = true;
        }

        internal void ShowSidebar(bool history)
        {
            sideHistory = history;
            var opening = sidebar.Visibility != Visibility.Visible;
            sidebar.Visibility = Visibility.Visible;
            if (opening) { sidebar.Width = 0; Slide(300, null); }
            sideList.Children.Clear();
            var head = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Center, Margin = new Thickness(0, 0, 0, 10) };
            var a = Ui.Button(Ui.Text("Закладки", 11), 100, () => ShowSidebar(false));
            var b = Ui.Button(Ui.Text("История", 11), 100, () => ShowSidebar(true));
            (history ? b : a).Back.Source = "btn_p";
            head.Children.Add(a); head.Children.Add(b);
            sideList.Children.Add(head);
            string day = null;
            foreach (var l in history ? Store.Data.History.Take(300) : Store.Flat(Store.Data.Favorites.Concat(Store.EdgeBookmarks())).Take(500))
            {
                var link = l;
                if (history)
                {
                    var d = link.Time.Date == DateTime.Today ? "Сегодня" : link.Time.Date == DateTime.Today.AddDays(-1) ? "Вчера" : link.Time.ToString("d MMMM");
                    if (d != day) { var h = Ui.Text(d, 11, Ui.Secondary, true); h.Margin = new Thickness(6, 6, 6, 2); sideList.Children.Add(h); day = d; }
                }
                var row = new Border { Background = Brushes.Transparent, Height = 22, Padding = new Thickness(6, 0, 6, 0), CornerRadius = new CornerRadius(4), ToolTip = link.Url, Child = Ui.Text(link.Title, 13) };
                row.MouseEnter += (s, e) => row.Background = Ui.Rgb(0x18000000);
                row.MouseLeave += (s, e) => row.Background = Brushes.Transparent;
                row.MouseLeftButtonUp += (s, e) => Go(link.Url);
                row.ContextMenu = Ui.Menu(("Открыть в новой вкладке", () => NewTab(link.Url, true)), ("Скопировать ссылку", () => Clipboard.SetText(link.Url)));
                sideList.Children.Add(row);
            }
        }

        internal void ClearHistory(Window owner = null)
        {
            var answer = MessageBox.Show(owner ?? this, "Очистить историю, файлы cookie и другие данные сайтов?\nЭто действие нельзя отменить.", "Очистить историю", MessageBoxButton.OKCancel, MessageBoxImage.Warning, MessageBoxResult.Cancel);
            if (answer != MessageBoxResult.OK) return;
            Store.Data.History.Clear(); Store.Data.HiddenFrequent.Clear();
            Store.Save();
            tabs.FirstOrDefault(t => t.Core != null)?.Core.Profile.ClearBrowsingDataAsync();
            if (sidebar.Visibility == Visibility.Visible) ShowSidebar(sideHistory);
            if (current.StartPage) FillStartPage();
        }

        // ---------------------------------------------------------------- share, passwords

        void ShowShare()
        {
            var url = current.StartPage ? null : current.Url;
            var menu = Ui.Menu(
                ("Добавить в Избранное", url == null ? (Action)null : AddFavorite),
                ("Отправить по почте", url == null ? (Action)null : () => Process.Start("mailto:?subject=" + Uri.EscapeDataString(current.Title) + "&body=" + Uri.EscapeDataString(url))),
                ("Скопировать ссылку", url == null ? (Action)null : () => Clipboard.SetText(url)),
                null,
                ("Открыть в Microsoft Edge", url == null ? (Action)null : () => Process.Start("msedge.exe", "\"" + url + "\"")));
            Ui.ShowMenu(menu, share);
        }

        async void ShowPasswords()
        {
            if (ICloud.PopupUrl == null) return;
            var view = new WebView2();
            var popup = new Popup
            {
                PlacementTarget = keyButton.IsVisible ? (UIElement)keyButton : field, Placement = PlacementMode.Bottom, StaysOpen = false, VerticalOffset = 4,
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
