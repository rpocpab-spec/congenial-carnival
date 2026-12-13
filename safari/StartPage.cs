using System;
using System.Collections.Generic;
using System.Linq;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Effects;

namespace MacSafari
{
    /// <summary>
    /// Начальная страница Safari 13: колонка 672, по шесть плиток 82×82 с шагом 118 и 151,
    /// папки с мини-значками, «Часто посещаемые», разделитель между разделами.
    /// </summary>
    public partial class BrowserWindow
    {
        Link openFolder;

        static string Sites(int n)
        {
            var m = n % 100;
            var d = n % 10;
            return n + (m >= 11 && m <= 14 ? " веб-сайтов" : d == 1 ? " веб-сайт" : d >= 2 && d <= 4 ? " веб-сайта" : " веб-сайтов");
        }

        static FrameworkElement Picture(Link l, double size, double radius)
        {
            var box = new Border { Width = size, Height = size, CornerRadius = new CornerRadius(radius) };
            var custom = Tiles.Icon(l);
            var icon = custom ?? Icons.Get(l.Url);
            if (Tiles.Letter(l)) return LetterTile(box, l, size);
            // у icloud.com свой значок мелкий и в рамке, поэтому берём облако из самой macOS
            if (custom == null && Uri.TryCreate(l.Url, UriKind.Absolute, out var address) && address.Host.EndsWith("icloud.com"))
            {
                box.Background = Brushes.White;
                box.Child = new Image { Source = Ui.Image("ICloudTile"), Width = size * 0.72, Height = size * 0.72, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center };
                return box;
            }
            // значок без своего фона (или мелкий) кладём по центру белой плитки с полями, а не растягиваем
            if (icon != null && (custom == null ? Icons.NeedsTile(icon) : Icons.Transparent(icon)))
            {
                var pixels = (icon as System.Windows.Media.Imaging.BitmapSource).PixelWidth;
                var inner = size * (pixels < 48 ? 0.45 : 0.64);
                box.Background = Brushes.White;
                box.Child = new Image { Source = icon, Width = inner, Height = inner, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center };
                return box;
            }
            if (icon != null)
            {
                box.Background = new ImageBrush(icon) { Stretch = Stretch.UniformToFill };
                return box;
            }
            return LetterTile(box, l, size);
        }

        static FrameworkElement LetterTile(Border box, Link l, double size)
        {
            var title = Tiles.Title(l);
            var letter = Ui.Text(string.IsNullOrEmpty(title) ? "•" : title.Substring(0, 1).ToUpper(), size * 0.55, Brushes.White);
            letter.HorizontalAlignment = HorizontalAlignment.Center;
            box.Background = Ui.Rgb(0xFF8E8E93);
            box.Child = letter;
            return box;
        }

        FrameworkElement Tile(Link l, bool frequent = false)
        {
            var cell = new StackPanel { Width = 82, Height = 151, Margin = new Thickness(0, 0, 36, 0), Background = Brushes.Transparent };
            FrameworkElement picture;
            if (l.Children != null && Tiles.Icon(l) == null)
            {
                var mini = new UniformGrid { Columns = 3, Rows = 3, Width = 70, Height = 70, Margin = new Thickness(9, 9, 0, 0), HorizontalAlignment = HorizontalAlignment.Left, VerticalAlignment = VerticalAlignment.Top };
                foreach (var x in Store.Flat(l.Children).Take(9))
                {
                    var p = Picture(x, 20, 3);
                    p.HorizontalAlignment = HorizontalAlignment.Left; p.VerticalAlignment = VerticalAlignment.Top;
                    mini.Children.Add(p);
                }
                picture = new Border { Width = 82, Height = 82, CornerRadius = new CornerRadius(8), Background = Ui.Rgb(0xFFDAD9DC), Child = mini };
            }
            else picture = Picture(l, 82, 8);
            var shadow = new Border { Width = 82, Height = 82, CornerRadius = new CornerRadius(8), Background = Brushes.White, Effect = new DropShadowEffect { Opacity = 0.2, ShadowDepth = 3, BlurRadius = 6, Direction = 270 }, CacheMode = new BitmapCache(2) };
            var stack = new Grid { Width = 82, Height = 82 };
            stack.Children.Add(shadow); stack.Children.Add(picture);
            cell.Children.Add(stack);

            var name = new TextBlock { Text = Tiles.Title(l), FontSize = 13, FontWeight = FontWeights.SemiBold, Foreground = Ui.Label, TextAlignment = TextAlignment.Center, TextWrapping = TextWrapping.Wrap, TextTrimming = TextTrimming.CharacterEllipsis, MaxHeight = 33, Margin = new Thickness(-4, 7, -4, 0) };
            cell.Children.Add(name);
            if (l.Children != null)
            {
                var n = Ui.Text(Sites(Store.Flat(l.Children).Count()), 12, Ui.Secondary);
                n.HorizontalAlignment = HorizontalAlignment.Center;
                cell.Children.Add(n);
            }
            cell.ToolTip = l.Url;
            var scale = new ScaleTransform();
            stack.RenderTransform = scale; stack.RenderTransformOrigin = new Point(0.5, 0.5);
            cell.MouseLeftButtonDown += (s, e) => stack.Opacity = 0.7;
            cell.MouseLeave += (s, e) => stack.Opacity = 1;
            cell.MouseLeftButtonUp += (s, e) =>
            {
                stack.Opacity = 1;
                if (l.Children != null) { openFolder = l; FillStartPage(); }
                else Go(l.Url);
            };
            var items = new List<(string, Action)?>();
            if (l.Children == null)
            {
                items.Add(("Открыть в новой вкладке", () => NewTab(l.Url, true)));
                items.Add(("Скопировать ссылку", () => Clipboard.SetText(l.Url)));
                items.Add(null);
            }
            items.Add(("Изменить название и значок…", () => new TileEditor(l, () => { UpdateFavorites(); FillStartPage(); }) { Owner = this }.ShowDialog()));
            if (l.Children == null)
            {
                var letter = Tiles.Letter(l);
                items.Add((letter ? "Вернуть значок сайта" : "Буква вместо значка", () => { Tiles.SetLetter(l, !letter); FillStartPage(); }));
            }
            if (frequent)
            {
                items.Add(("Удалить", () => RemoveFrequent(l)));
                items.Add(("Скрыть раздел «Часто посещаемые»", () => ShowFrequent(false)));
            }
            else if (Store.Data.Favorites.Contains(l))
                items.Add(("Удалить", () => { Store.Data.Favorites.Remove(l); Store.Save(); UpdateFavorites(); FillStartPage(); }));
            cell.ContextMenu = Ui.Menu(items.ToArray());
            return cell;
        }

        internal void RemoveFrequent(Link l)
        {
            if (Uri.TryCreate(l.Url, UriKind.Absolute, out var u)) Store.Data.HiddenFrequent.Add(u.Host);
            Store.Save();
            FillStartPage();
        }

        internal void ShowFrequent(bool show)
        {
            Store.Data.HideFrequent = !show;
            Store.Save();
            FillStartPage();
        }

        string startKey;
        int iconVersion;
        ImageSource startPicture;

        void FillStartPage()
        {
            string Key(IEnumerable<Link> links) => string.Join("\n", links.Select(x => x.Title + "|" + x.Url + (x.Children == null ? "" : "[" + Key(x.Children) + "]")));
            var key = openFolder?.Title + "#" + Tiles.Version + "#" + iconVersion + Store.Data.MoreFavorites + Store.Data.MoreFrequent + Store.Data.HideFrequent + "#" +
                Key(Store.Data.Favorites.Concat(Store.EdgeBookmarks())) + "#" + Key(Store.Frequent(24));
            // пересборка всех плиток при каждом переключении вкладок даёт рывок
            if (key == startKey && startPage.Content != null) return;
            startKey = key;
            startPicture = null;
            var page = new StackPanel { Width = 672, Margin = new Thickness(20, 0, 20, 20), HorizontalAlignment = HorizontalAlignment.Center };
            void Section(string title, List<Link> links, bool? more, Action toggle, Action back = null, bool frequent = false)
            {
                if (links.Count == 0) return;
                if (page.Children.Count > 0) page.Children.Add(new Border { Height = 1, Background = Ui.Rgb(0x19000000), Margin = new Thickness(0, 0, 0, 11) });
                var head = new Grid { Height = 28, Margin = new Thickness(0, page.Children.Count == 0 ? 31 : 0, 0, page.Children.Count == 0 ? 19 : 18) };
                var h = Ui.Text(back != null ? "‹  " + title : title, 21, null, true);
                h.HorizontalAlignment = HorizontalAlignment.Left;
                if (back != null) { h.Background = Brushes.Transparent; h.Cursor = Cursors.Hand; h.MouseLeftButtonUp += (s, e) => back(); }
                head.Children.Add(h);
                if (more != null && links.Count > 12)
                {
                    // «Показать больше» с квадратиком-уголком, как в Safari 13
                    var m = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right, VerticalAlignment = VerticalAlignment.Center, Background = Brushes.Transparent };
                    m.Children.Add(Ui.Text(more.Value ? "Показать меньше" : "Показать больше", 14, Ui.Secondary));
                    var chevron = new System.Windows.Shapes.Path
                    {
                        Data = Geometry.Parse(more.Value ? "M0,4.5 L4,0.5 L8,4.5" : "M0,0.5 L4,4.5 L8,0.5"), Width = 8, Height = 5, Stroke = Brushes.White, StrokeThickness = 1.6,
                        HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center
                    };
                    m.Children.Add(new Border { Width = 15, Height = 15, CornerRadius = new CornerRadius(3), Background = Ui.Rgb(0x55000000), Margin = new Thickness(8, 1, 0, 0), Child = chevron });
                    m.MouseLeftButtonUp += (s, e) => toggle();
                    head.Children.Add(m);
                }
                page.Children.Add(head);
                var wrap = new WrapPanel { Width = 708, HorizontalAlignment = HorizontalAlignment.Left, Margin = new Thickness(0, 0, -36, 0) };
                foreach (var l in more == true || back != null ? links : links.Take(12).ToList()) wrap.Children.Add(Tile(l, frequent));
                page.Children.Add(wrap);
            }
            if (isPrivate)
            {
                var h = Ui.Text("Частный доступ включён", 20, null, true);
                h.Margin = new Thickness(0, 40, 0, 8);
                page.Children.Add(h);
                var t = Ui.Text("Safari не запоминает посещённые страницы, поисковые запросы и данные автозаполнения из этого окна.", 13, Ui.Secondary);
                t.TextWrapping = TextWrapping.Wrap;
                page.Children.Add(t);
            }
            else if (openFolder != null)
                Section(openFolder.Title, openFolder.Children, null, null, () => { openFolder = null; FillStartPage(); });
            else
            {
                Section("Избранное", Store.Data.Favorites.Concat(Store.EdgeBookmarks()).ToList(), Store.Data.MoreFavorites,
                    () => { Store.Data.MoreFavorites = !Store.Data.MoreFavorites; Store.Save(); FillStartPage(); });
                if (!Store.Data.HideFrequent)
                    Section("Часто посещаемые", Store.Frequent(Store.Data.MoreFrequent ? 24 : 12), Store.Data.MoreFrequent,
                        () => { Store.Data.MoreFrequent = !Store.Data.MoreFrequent; Store.Save(); FillStartPage(); }, frequent: true);
            }
            startPage.Content = page;
        }
    }
}
