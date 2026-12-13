using System;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;
using System.Windows.Media.Effects;
using System.Windows.Threading;

namespace MacSafari
{
    /// <summary>
    /// Обзор вкладок: текущая страница «улетает» в свою карточку пружиной 0,36 с (масса 3, жёсткость 2800, затухание 190 —
    /// значения из кода Safari). Поля 45, не больше четырёх карточек в ряд.
    /// </summary>
    public partial class BrowserWindow
    {
        const double ZoomTime = 0.36;
        bool overviewBusy;

        // Всё ниже снято с кода Safari 13 (VisualTabPickerLayoutEngine, VisualTabPickerThumbnailView, VisualTabPickerNewTabView)
        const double HeaderHeight = 25, CloseSize = 19, TileMinWidth = 180, RowGap = 45, TopInset = 25, SideExtra = 30, PlusShare = 0.17;
        const int MaxColumns = 4;

        /// <summary>Плитка под номером i из count (плитка «+» тоже считается). Высота вместе с полоской названия.</summary>
        internal static Rect TileRect(int i, int count, double width, double ratio)
        {
            int max = Math.Max(1, Math.Min(MaxColumns, (int)(width / TileMinWidth)));
            int columns = Math.Max(1, Math.Min(count, max));
            // чем меньше плиток, тем шире поля между ними
            double gap = columns == 1 ? 0.4 * width / 2 : columns == 2 ? 0.2 * width / 3 : columns == 3 ? 0.1 * width / 4 : 20;
            double side = gap + SideExtra;
            double w = (width - 2 * side - (columns - 1) * gap) / columns;
            double h = w * ratio + HeaderHeight;
            var r = new Rect(side + (i % columns) * (w + gap), TopInset + (i / columns) * (h + RowGap), w, h);
            r.X = Math.Round(r.X); r.Y = Math.Round(r.Y); r.Width = Math.Round(r.Width); r.Height = Math.Round(r.Height);
            return r;
        }

        /// <summary>Тень и обводка плитки: прозрачность тени 0,21, радиус 9, вниз на 7; обводка — чёрный 10 % снаружи.</summary>
        static Grid Tile(double w, double h, UIElement body)
        {
            var face = new Grid { Width = w, Height = h };
            face.Children.Add(new Border { Background = Ui.Window_, CacheMode = new BitmapCache(), Effect = new DropShadowEffect { Opacity = 0.21, BlurRadius = 18, ShadowDepth = 7, Direction = 270 } });
            face.Children.Add(body);
            face.Children.Add(new Border { Margin = new Thickness(-1), BorderThickness = new Thickness(1), BorderBrush = Ui.Rgb(0x1A000000), IsHitTestVisible = false });
            return face;
        }

        internal async void ToggleOverview()
        {
            if (overviewBusy) return;
            if (overview.Visibility == Visibility.Visible) { LeaveOverview(current); return; }
            overviewBusy = true;
            // кнопка должна отвечать сразу: долгий снимок не ждём, а подставляем в карточку, когда будет готов
            var shooting = current;
            var shot = Capture(shooting);
            await Task.WhenAny(shot, Task.Delay(70));
            FillOverview(true, shooting, shot);
            overview.Visibility = Visibility.Visible;
            startPage.Visibility = Visibility.Collapsed;
            // the web view is a separate window and would cover the overview
            await Dispatcher.InvokeAsync(() => { }, DispatcherPriority.Render);
            foreach (var t in tabs)
            {
                // снимаемая страница уходит за край, а не прячется: скрытую снять нельзя
                if (t == shooting && !shot.IsCompleted) { Park(t, true); HideAfter(t, shot); }
                else t.View.Visibility = Visibility.Hidden;
            }
            overviewBusy = false;
        }

        /// <summary>
        /// Раскладывает плитки. При входе они появляются с анимацией; после крестика оставшиеся просто встают на новые
        /// места — Safari убирает плитку и перекладывает сетку без анимации.
        /// </summary>
        void FillOverview(bool entering, Tab shooting = null, Task shot = null)
        {
            var canvas = new Canvas { VerticalAlignment = VerticalAlignment.Top };
            double width = content.ActualWidth, ratio = Math.Min(1, content.ActualHeight / Math.Max(1, content.ActualWidth));
            int count = tabs.Count + 1;
            var spring = new Spring(3, 2800, 190, ZoomTime);
            for (int i = 0; i < tabs.Count; i++)
            {
                var tab = tabs[i];
                var r = TileRect(i, count, width, ratio);
                double w = r.Width, h = r.Height;
                var picture = new Border { Background = !tab.StartPage ? Brushes.White : translucent ? startPage.Background : Ui.Rgb(0xFFD4D3D6) };
                if (tab.Preview != null) picture.Background = new ImageBrush(tab.Preview) { Stretch = Stretch.UniformToFill, AlignmentY = AlignmentY.Top };

                // полоска названия: значок 18 и текст 11 посередине, крестик 19×19 слева
                var label = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(28, 0, 28, 0) };
                var icon = tab.StartPage ? null : tab.Favicon;
                if (icon != null) label.Children.Add(new Image { Source = icon, Width = 18, Height = 18, Margin = new Thickness(0, 0, 1, 0) });
                var title = Ui.Text(tab.Title, 11);
                title.MaxWidth = Math.Max(20, w - 56 - (icon == null ? 0 : 19));
                title.VerticalAlignment = VerticalAlignment.Center;
                label.Children.Add(title);
                var close = Ui.Button(Ui.Icon("TabCloseButton", 0.6), CloseSize, null, null, true);
                close.Height = CloseSize; close.HorizontalAlignment = HorizontalAlignment.Left; close.VerticalAlignment = VerticalAlignment.Center;
                close.Margin = new Thickness(1, 0, 0, 0); close.Opacity = 0;
                close.Click += (s, e) => { e.Handled = true; CloseTab(tab); };
                var header = new Grid { Height = HeaderHeight, Background = Ui.Window_ };
                header.Children.Add(label); header.Children.Add(close);

                var body = new DockPanel();
                DockPanel.SetDock(header, Dock.Top);
                body.Children.Add(header); body.Children.Add(picture);
                var face = Tile(w, h, body);
                face.MouseEnter += (s, e) => Anim.To(close, OpacityProperty, 1, 0.16);
                face.MouseLeave += (s, e) => Anim.To(close, OpacityProperty, 0, 0.16);
                face.MouseLeftButtonUp += (s, e) => { if (!(e.OriginalSource is DependencyObject d && IsInside(d, close))) LeaveOverview(tab); };
                Canvas.SetLeft(face, r.X); Canvas.SetTop(face, r.Y);
                canvas.Children.Add(face);
                face.Tag = tab;
                if (tab == shooting && !shot.IsCompleted) Fill(picture, tab, shot);
                if (!entering) continue;
                if (tab == current)
                {
                    Panel.SetZIndex(face, 10);
                    // сквозь начальную страницу видно размытие: непрозрачная подложка появляется постепенно, пока карточка уменьшается
                    if (tab.StartPage && translucent) Anim.To(face.Children[0], OpacityProperty, 1, ZoomTime, null, null, 0);
                    // из полного размера страницы — в карточку
                    var scale = new ScaleTransform(1, 1);
                    var move = new TranslateTransform();
                    face.RenderTransform = new TransformGroup { Children = { scale, move } };
                    double sx = content.ActualWidth / w, sy = content.ActualHeight / (h - HeaderHeight);
                    Anim.To(scale, ScaleTransform.ScaleXProperty, 1, ZoomTime, spring, sx);
                    Anim.To(scale, ScaleTransform.ScaleYProperty, 1, ZoomTime, spring, sy);
                    Anim.To(move, TranslateTransform.XProperty, 0, ZoomTime, spring, -r.X);
                    Anim.To(move, TranslateTransform.YProperty, 0, ZoomTime, spring, -r.Y - HeaderHeight * sy);
                }
                else Anim.FadeIn(face, ZoomTime);
            }
            // плитка «+»: новая вкладка прямо из обзора
            var last = TileRect(tabs.Count, count, width, ratio);
            var sign = new Image { Source = Ui.Image("VisualTabPickerAddNewTab"), Width = last.Width * PlusShare, Height = last.Width * PlusShare, HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center };
            var plusTile = new Grid { Width = last.Width, Height = last.Height, Background = Ui.Rgb(0x1A000000), Tag = "new" };
            plusTile.Children.Add(sign);
            plusTile.MouseLeftButtonUp += (s, e) => { overview.Visibility = Visibility.Collapsed; NewTab(null, true); };
            Canvas.SetLeft(plusTile, last.X); Canvas.SetTop(plusTile, last.Y);
            if (entering) Anim.FadeIn(plusTile, ZoomTime);
            canvas.Children.Add(plusTile);
            canvas.Height = last.Bottom + RowGap;
            overview.Content = canvas;
        }

        async void Fill(Border picture, Tab tab, Task shot)
        {
            await Task.WhenAny(shot, Task.Delay(2000));
            if (tab.Preview != null) picture.Background = new ImageBrush(tab.Preview) { Stretch = Stretch.UniformToFill, AlignmentY = AlignmentY.Top };
        }

        async void HideAfter(Tab t, Task shot)
        {
            await Task.WhenAny(shot, Task.Delay(2000));
            if (overview.Visibility == Visibility.Visible && tabs.Contains(t)) t.View.Visibility = Visibility.Hidden;
            Park(t, t.Veiled);
        }

        async void LeaveOverview(Tab tab)
        {
            if (overviewBusy || !(overview.Content is Canvas canvas)) { Select(tab); return; }
            var face = canvas.Children.OfType<Grid>().FirstOrDefault(g => g.Tag == tab);
            if (face == null) { Select(tab); return; }
            overviewBusy = true;
            Panel.SetZIndex(face, 20);
            var at = face.TranslatePoint(new Point(), overview);
            var scale = new ScaleTransform(1, 1);
            var move = new TranslateTransform();
            face.RenderTransform = new TransformGroup { Children = { scale, move } };
            var spring = new Spring(3, 2800, 190, ZoomTime);
            // на весь экран растягивается снимок, полоска названия уезжает за верхний край
            scale.ScaleX = content.ActualWidth / face.Width; scale.ScaleY = content.ActualHeight / (face.Height - HeaderHeight);
            move.X = -at.X; move.Y = -at.Y - HeaderHeight * scale.ScaleY;
            Anim.To(scale, ScaleTransform.ScaleXProperty, scale.ScaleX, ZoomTime, spring, 1);
            Anim.To(scale, ScaleTransform.ScaleYProperty, scale.ScaleY, ZoomTime, spring, 1);
            Anim.To(move, TranslateTransform.XProperty, move.X, ZoomTime, spring, 0);
            Anim.To(move, TranslateTransform.YProperty, move.Y, ZoomTime, spring, 0);
            // и обратно: подложка и соседние карточки тают, чтобы прозрачность не менялась скачком в конце
            if (tab.StartPage && translucent) Anim.To(face.Children[0], OpacityProperty, 0, ZoomTime, null, null, 1);
            foreach (UIElement other in canvas.Children)
                if (other != face) Anim.To(other, OpacityProperty, 0, ZoomTime * 0.7, null, null, 1);
            await Task.Delay((int)(ZoomTime * 1000));
            overviewBusy = false;
            Select(tab);
        }
    }
}
