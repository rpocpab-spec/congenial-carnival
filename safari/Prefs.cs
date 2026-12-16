using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Markup;
using System.Windows.Media;
using System.Windows.Shell;

namespace MacSafari
{
    /// <summary>Окно настроек Safari: 675 точек в ширину, разделы со значками из прошивки.</summary>
    sealed class Prefs : Window
    {
        static Prefs open;
        readonly BrowserWindow browser;
        internal readonly StackPanel tabs = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Center };
        readonly Border body = new Border { Padding = new Thickness(0, 18, 0, 22) };
        readonly TextBlock caption = Ui.Text("", 13, null, true);

        static readonly ControlTemplate check = (ControlTemplate)XamlReader.Parse(
            "<ControlTemplate xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' TargetType='CheckBox'>" +
            "<StackPanel Orientation='Horizontal' Background='Transparent'><Grid Width='14' Height='14' Margin='0,0,6,0'><Border x:Name='b' CornerRadius='3' Background='White' BorderBrush='#40000000' BorderThickness='0.5,0.5,0.5,1'/>" +
            "<Path x:Name='m' Data='M3,7 L6,10 L11,3.5' Stroke='White' StrokeThickness='1.8' Visibility='Hidden'/></Grid><ContentPresenter VerticalAlignment='Center'/></StackPanel>" +
            "<ControlTemplate.Triggers><Trigger Property='IsChecked' Value='True'><Setter TargetName='b' Property='Background' Value='#007AFF'/><Setter TargetName='m' Property='Visibility' Value='Visible'/></Trigger></ControlTemplate.Triggers></ControlTemplate>");

        public static void Show(BrowserWindow browser, int page = -1)
        {
            if (open == null) { open = new Prefs(browser); open.Closed += (s, e) => open = null; open.Show(); }
            open.Activate();
            if (page >= 0) ((Button)open.tabs.Children[page]).RaiseEvent(new RoutedEventArgs(System.Windows.Controls.Primitives.ButtonBase.ClickEvent));
        }

        Prefs(BrowserWindow browser)
        {
            this.browser = browser;
            Title = "Настройки";
            Width = 675; SizeToContent = SizeToContent.Height; ResizeMode = ResizeMode.NoResize;
            WindowStartupLocation = WindowStartupLocation.CenterScreen;
            FontFamily = Ui.Font; UseLayoutRounding = true; Background = Ui.Window_;
            RenderOptions.SetBitmapScalingMode(this, BitmapScalingMode.HighQuality);
            WindowChrome.SetWindowChrome(this, new WindowChrome { CaptionHeight = 24, ResizeBorderThickness = new Thickness(0), GlassFrameThickness = new Thickness(0, 0, 0, 1), CornerRadius = new CornerRadius(0), UseAeroCaptionButtons = false });
            var head = new Grid { Height = 24 };
            var lights = Ui.TrafficLights(this); lights.HorizontalAlignment = HorizontalAlignment.Left;
            caption.HorizontalAlignment = HorizontalAlignment.Center;
            head.Children.Add(caption); head.Children.Add(lights);
            var top = new StackPanel();
            top.Children.Add(head); top.Children.Add(tabs);
            var all = new StackPanel();
            all.Children.Add(new Border { Child = top, Background = new LinearGradientBrush(Color.FromRgb(0xEC, 0xEC, 0xEC), Color.FromRgb(0xD4, 0xD4, 0xD4), 90), BorderBrush = Ui.Rgb(0xFFB8B8B8), BorderThickness = new Thickness(0, 0, 0, 1) });
            all.Children.Add(body);
            Content = all;
            Page("Основные", null, General);
            Page("Вкладки", "PrefTabs", Tabs);
            Page("Пароли", "PrefPasswords", Passwords);
            Page("Поиск", "PrefSearch", Search);
            Page("Конфиденциальность", "PrefPrivacy", Privacy);
            Page("Расширения", "PrefExtensions", ExtensionsPage);
            ((Button)tabs.Children[0]).RaiseEvent(new RoutedEventArgs(System.Windows.Controls.Primitives.ButtonBase.ClickEvent));
        }

        void Page(string name, string icon, Func<UIElement> make)
        {
            var box = new StackPanel();
            FrameworkElement picture;
            if (icon != null) { picture = new Image { Source = Ui.Image(icon), Width = 32, Height = 32 }; }
            else picture = new Viewbox { Width = 30, Height = 32, Child = new System.Windows.Shapes.Path { Stroke = Ui.Rgb(0xFF6E6E73), StrokeThickness = 3.2, Width = 32, Height = 32,
                Data = Geometry.Parse("M16,9 a7,7 0 1,0 0.01,0 Z M16,2 V8 M16,24 V30 M2,16 H8 M24,16 H30 M6,6 L10.5,10.5 M21.5,21.5 L26,26 M26,6 L21.5,10.5 M10.5,21.5 L6,26") } };
            box.Children.Add(picture);
            var t = Ui.Text(name, 11); t.HorizontalAlignment = HorizontalAlignment.Center;
            box.Children.Add(t);
            var b = Ui.Button(box, double.NaN, null, null, true);
            b.Height = 52; b.MinWidth = 62; b.Padding = new Thickness(6, 2, 6, 2); b.Margin = new Thickness(1, 0, 1, 3);
            b.Click += (s, e) =>
            {
                foreach (Button x in tabs.Children) x.Background = Brushes.Transparent;
                b.Background = Ui.Rgb(0x1A000000);
                caption.Text = name;
                var page = make();
                body.Child = page;
                Anim.FadeIn(page, 0.15);
            };
            tabs.Children.Add(b);
        }

        static StackPanel Column() => new StackPanel { Margin = new Thickness(40, 0, 40, 0) };

        static void Row(StackPanel p, string label, UIElement control)
        {
            var g = new Grid { Margin = new Thickness(0, 4, 0, 4) };
            g.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(250) });
            g.ColumnDefinitions.Add(new ColumnDefinition());
            var t = Ui.Text(label, 13); t.HorizontalAlignment = HorizontalAlignment.Right; t.Margin = new Thickness(0, 0, 8, 0);
            g.Children.Add(t);
            Grid.SetColumn(control, 1); g.Children.Add(control);
            p.Children.Add(g);
        }

        /// <summary>Выпадающая кнопка macOS: значение и две стрелочки.</summary>
        static UIElement Choice(string[] values, int chosen, Action<int> set)
        {
            MacButton b = null;
            b = Ui.Button(null, 240, () =>
                Ui.ShowMenu(Ui.Menu(values.Select((v, i) => ((string, Action)?)(v, () => { set(i); Store.Save(); Label(v); })).ToArray()), b));
            void Label(string v)
            {
                var g = new Grid { Width = 224 };
                g.Children.Add(Ui.Text(v, 13));
                var arrows = Ui.Text("⌃⌄", 9, Ui.Secondary); arrows.HorizontalAlignment = HorizontalAlignment.Right;
                g.Children.Add(arrows);
                b.SetContent(g);
            }
            Label(values[Math.Max(0, Math.Min(values.Length - 1, chosen))]);
            b.HorizontalAlignment = HorizontalAlignment.Left;
            return b;
        }

        static CheckBox Check(string text, bool value, Action<bool> set)
        {
            var c = new CheckBox { Content = Ui.Text(text, 13), IsChecked = value, Template = check, Margin = new Thickness(0, 2, 0, 2), Focusable = false };
            c.Click += (s, e) => { set(c.IsChecked == true); Store.Save(); };
            return c;
        }

        static TextBox Field(string value, Action<string> set)
        {
            var t = new TextBox { Text = value, Width = 240, Height = 21, FontSize = 13, HorizontalAlignment = HorizontalAlignment.Left, BorderBrush = Ui.Rgb(0x40000000), BorderThickness = new Thickness(0.5), Padding = new Thickness(2, 1, 2, 0) };
            t.LostKeyboardFocus += (s, e) => { set(t.Text.Trim()); Store.Save(); };
            return t;
        }

        UIElement General()
        {
            var p = Column();
            Row(p, "При открытии Safari:", Choice(new[] { "Новое окно", "Все окна из прошлого сеанса" }, Store.Data.OpenAtStart, i => Store.Data.OpenAtStart = i));
            Row(p, "В новых вкладках открывать:", Choice(new[] { "Начальная страница", "Домашняя страница", "Пустая страница" }, Store.Data.NewTabs, i => Store.Data.NewTabs = i));
            Row(p, "Домашняя страница:", Field(Store.Data.Homepage, v => Store.Data.Homepage = v));
            var agent = Field(Store.Data.UserAgent ?? "", v => Store.Data.UserAgent = v.Length == 0 ? null : v);
            agent.ToolTip = "Пусто — " + BrowserWindow.SafariAgent + "\nДействует для новых вкладок.";
            Row(p, "User-Agent (пусто — Safari):", agent);
            var make = Ui.Button(Ui.Text("Сделать MacSafari основным…", 13), 240, () =>
            {
                try { DefaultBrowser.Register(); DefaultBrowser.OpenSettings(); }
                catch (Exception e) { MessageBox.Show(this, "Не получилось: " + e.Message, "Safari"); }
            });
            make.HorizontalAlignment = HorizontalAlignment.Left;
            Row(p, "Веб-браузер по умолчанию:", make);
            var folder = Store.Data.Downloads ?? Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile), "Downloads");
            MacButton pick = null;
            pick = Ui.Button(Ui.Text(Path.GetFileName(folder.TrimEnd('\\')) + "…", 13), 240, () =>
            {
                using (var d = new System.Windows.Forms.FolderBrowserDialog { SelectedPath = folder })
                    if (d.ShowDialog() == System.Windows.Forms.DialogResult.OK)
                    {
                        Store.Data.Downloads = folder = d.SelectedPath; Store.Save();
                        pick.SetContent(Ui.Text(Path.GetFileName(folder.TrimEnd('\\')) + "…", 13));
                        browser.ApplyDownloads();
                    }
            });
            pick.HorizontalAlignment = HorizontalAlignment.Left;
            Row(p, "Место загрузки файлов:", pick);
            var blur = Check("Полупрозрачность (после перезапуска)", !Store.Data.NoBlur, v => Store.Data.NoBlur = !v);
            Row(p, "Оформление:", blur);
            return p;
        }

        UIElement Tabs()
        {
            var p = Column(); p.Margin = new Thickness(150, 0, 60, 0);
            p.Children.Add(Check("Показывать «Часто посещаемые» на начальной странице", !Store.Data.HideFrequent, v =>
            {
                Store.Data.HideFrequent = !v;
                foreach (var w in Application.Current.Windows.OfType<BrowserWindow>()) w.ShowFrequent(v);
            }));
            p.Children.Add(Check("Всегда показывать строку вкладок", Store.Data.AlwaysTabBar, v => { Store.Data.AlwaysTabBar = v; browser.TabsChanged(); }));
            p.Children.Add(Check("Ctrl+1 … Ctrl+9 переключают вкладки", !Store.Data.NoNumberKeys, v => Store.Data.NoNumberKeys = !v));
            return p;
        }

        UIElement Passwords()
        {
            var p = Column();
            var t = Ui.Text("Связка ключей iCloud: " + ICloud.Status, 13, null, true);
            p.Children.Add(t);
            var how = Ui.Text("Установите «iCloud для Windows» из Microsoft Store, войдите в Apple ID и включите «Пароли». " +
                "Затем установите в Microsoft Edge расширение «Пароли iCloud» и перезапустите Safari. В строке инструментов появится кнопка с ключом.", 13);
            how.TextWrapping = TextWrapping.Wrap; how.Margin = new Thickness(0, 8, 0, 0);
            p.Children.Add(how);
            return p;
        }

        UIElement Search()
        {
            var p = Column();
            Row(p, "Поисковая система:", Choice(Store.Engines.Select(x => x.Name).ToArray(), Store.Data.Search, i => Store.Data.Search = i));
            return p;
        }

        UIElement ExtensionsPage()
        {
            var p = Column();
            var list = new StackPanel();
            var all = Extensions.Installed(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData));
            foreach (var e in all)
            {
                var row = new StackPanel { Orientation = Orientation.Horizontal, Height = 26 };
                var error = Ui.Text("", 11, Ui.Rgb(0xFFE0383E));
                var c = new CheckBox { IsChecked = Store.Data.Extensions.Contains(e.Id), Template = check, VerticalAlignment = VerticalAlignment.Center, Focusable = false, Margin = new Thickness(0, 0, 4, 0) };
                c.Click += async (s, a) =>
                {
                    var problem = await browser.SetExtension(e, c.IsChecked == true);
                    if (problem != null) { c.IsChecked = false; error.Text = "  не загрузилось: " + problem; }
                };
                row.Children.Add(c);
                row.Children.Add(new Image { Source = Extensions.Picture(e), Width = 18, Height = 18, Margin = new Thickness(0, 0, 8, 0) });
                row.Children.Add(Ui.Text(e.Name, 13));
                row.Children.Add(error);
                list.Children.Add(row);
            }
            var scroll = Ui.Scroll(list);
            scroll.MaxHeight = 260;
            p.Children.Add(scroll);
            var how = Ui.Text(all.Count == 0 ? "Расширения не найдены. Установите нужное в Microsoft Edge (из магазина Edge или Chrome) или добавьте распакованное расширение кнопкой ниже."
                : "Здесь расширения, установленные в Microsoft Edge и Chrome. Отметьте те, что нужны в Safari. Не все расширения работают в этом движке.", 11, Ui.Secondary);
            how.TextWrapping = TextWrapping.Wrap; how.Margin = new Thickness(0, 10, 0, 0);
            p.Children.Add(how);
            var addUnpacked = Ui.Button(Ui.Text("Добавить распакованное…", 13), 190, () =>
            {
                using (var d = new System.Windows.Forms.FolderBrowserDialog { Description = "Папка распакованного расширения (в ней лежит manifest.json)" })
                {
                    if (d.ShowDialog() != System.Windows.Forms.DialogResult.OK) return;
                    var from = d.SelectedPath;
                    if (!File.Exists(Path.Combine(from, "manifest.json")))
                    {
                        var inner = Directory.GetDirectories(from).FirstOrDefault(x => File.Exists(Path.Combine(x, "manifest.json")));
                        if (inner == null) { how.Text = "В выбранной папке нет manifest.json: выберите саму папку расширения."; return; }
                        from = inner;
                    }
                    var to = Path.Combine(Store.Root, "unpacked", Path.GetFileName(from.TrimEnd('\\')));
                    try
                    {
                        if (Directory.Exists(to)) Directory.Delete(to, true);
                        ICloud.Copy(from, to);
                    }
                    catch (Exception x) { how.Text = "Не удалось скопировать: " + x.Message; return; }
                    ((Button)tabs.Children[5]).RaiseEvent(new RoutedEventArgs(System.Windows.Controls.Primitives.ButtonBase.ClickEvent));
                }
            });
            addUnpacked.HorizontalAlignment = HorizontalAlignment.Left; addUnpacked.Margin = new Thickness(0, 12, 0, 0);
            p.Children.Add(addUnpacked);
            var buttons = new CheckBox { IsChecked = Store.Data.ExtensionButtons, Template = check, Content = Ui.Text("Показывать кнопки расширений на панели", 13), Focusable = false, Margin = new Thickness(0, 12, 0, 0) };
            buttons.Click += (s, a) =>
            {
                Store.Data.ExtensionButtons = buttons.IsChecked == true; Store.Save();
                foreach (var w in Application.Current.Windows.OfType<BrowserWindow>()) w.UpdateExtensionButtons();
            };
            p.Children.Add(buttons);
            return p;
        }

        UIElement Privacy()
        {
            var p = Column(); p.Margin = new Thickness(150, 0, 60, 0);
            var clear = Ui.Button(Ui.Text("Очистить историю…", 13), 170, () => browser.ClearHistory(this));
            clear.HorizontalAlignment = HorizontalAlignment.Left;
            p.Children.Add(clear);
            var t = Ui.Text("Удаляет историю посещений, файлы cookie и другие данные сайтов.", 11, Ui.Secondary);
            t.Margin = new Thickness(0, 8, 0, 0);
            p.Children.Add(t);
            return p;
        }
    }
}
