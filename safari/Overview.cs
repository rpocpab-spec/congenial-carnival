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

        Rect CardRect(int i, int count, double width, out double cardWidth, out double cardHeight)
        {
            int columns = Math.Max(1, Math.Min(Math.Min(4, count < 2 ? 2 : count), (int)((width - 90 + 25) / 205)));
            cardWidth = (width - 90 - 25 * (columns - 1)) / columns;
            cardHeight = cardWidth * Math.Min(1, content.ActualHeight / Math.Max(1, content.ActualWidth));
            return new Rect(45 + (i % columns) * (cardWidth + 25), 45 + (i / columns) * (cardHeight + 45), cardWidth, cardHeight);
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
            var canvas = new Canvas { VerticalAlignment = VerticalAlignment.Top };
            double width = content.ActualWidth;
            var spring = new Spring(3, 2800, 190, ZoomTime);
            for (int i = 0; i < tabs.Count; i++)
            {
                var tab = tabs[i];
                var r = CardRect(i, tabs.Count, width, out var w, out var h);
                var picture = new Border { Width = w, Height = h, CornerRadius = new CornerRadius(5), Background = tab.StartPage ? Ui.Rgb(0xFFD4D3D6) : Brushes.White };
                var shade = new Border { CornerRadius = new CornerRadius(5), Background = Brushes.White, CacheMode = new BitmapCache(), Effect = new DropShadowEffect { Opacity = 0.21, BlurRadius = 18, ShadowDepth = 7, Direction = 270 } };
                if (tab.Preview != null) picture.Background = new ImageBrush(tab.Preview) { Stretch = Stretch.UniformToFill, AlignmentY = AlignmentY.Top };
                var close = Ui.Button(Ui.Icon("TabCloseButton", 0.7), 19, null, null, true);
                close.Height = 19; close.Background = Ui.Rgb(0xE6FFFFFF); close.HorizontalAlignment = HorizontalAlignment.Left; close.VerticalAlignment = VerticalAlignment.Top;
                close.Margin = new Thickness(5); close.Opacity = 0;
                close.Clip = new EllipseGeometry(new Point(9.5, 9.5), 9.5, 9.5);
                var outline = new Border { CornerRadius = new CornerRadius(8), BorderThickness = new Thickness(3), BorderBrush = Ui.Rgb(0x993B99FC), Margin = new Thickness(-3), Opacity = 0, IsHitTestVisible = false };
                close.Click += (s, e) => { e.Handled = true; CloseTab(tab); overview.Visibility = Visibility.Collapsed; if (tabs.Count > 0) ToggleOverview(); };
                var face = new Grid { Width = w, Height = h };
                face.Children.Add(shade); face.Children.Add(picture); face.Children.Add(outline); face.Children.Add(close);
                face.MouseEnter += (s, e) => { Anim.To(close, OpacityProperty, 1, 0.16); Anim.To(outline, OpacityProperty, 1, 0.16); };
                face.MouseLeave += (s, e) => { Anim.To(close, OpacityProperty, 0, 0.16); Anim.To(outline, OpacityProperty, 0, 0.16); };
                face.MouseLeftButtonUp += (s, e) => { if (!(e.OriginalSource is DependencyObject d && IsInside(d, close))) LeaveOverview(tab); };
                Canvas.SetLeft(face, r.X); Canvas.SetTop(face, r.Y);
                var title = Ui.Text(tab.Title, 11);
                title.Width = w; title.TextAlignment = TextAlignment.Center;
                Canvas.SetLeft(title, r.X); Canvas.SetTop(title, r.Bottom + 9);
                canvas.Children.Add(face); canvas.Children.Add(title);
                canvas.Height = Math.Max(canvas.Height is double ch && !double.IsNaN(ch) ? ch : 0, r.Bottom + 45);
                face.Tag = tab;
                if (tab == shooting && !shot.IsCompleted) Fill(picture, tab, shot);
                if (tab == current)
                {
                    Panel.SetZIndex(face, 10);
                    // из полного размера страницы — в карточку
                    var scale = new ScaleTransform(1, 1);
                    var move = new TranslateTransform();
                    face.RenderTransform = new TransformGroup { Children = { scale, move } };
                    Anim.To(scale, ScaleTransform.ScaleXProperty, 1, ZoomTime, spring, content.ActualWidth / w);
                    Anim.To(scale, ScaleTransform.ScaleYProperty, 1, ZoomTime, spring, content.ActualHeight / h);
                    Anim.To(move, TranslateTransform.XProperty, 0, ZoomTime, spring, -r.X);
                    Anim.To(move, TranslateTransform.YProperty, 0, ZoomTime, spring, -r.Y);
                }
                else Anim.FadeIn(face, ZoomTime);
                Anim.FadeIn(title, ZoomTime);
            }
            // новая вкладка прямо из обзора
            var add = Ui.Button(Ui.Icon("Plus", 0.6), 28, () => { overview.Visibility = Visibility.Collapsed; NewTab(null, true); }, "Новая вкладка", true);
            add.Height = 28; add.Background = Ui.Rgb(0xB3FFFFFF); add.Clip = new EllipseGeometry(new Point(14, 14), 14, 14);
            Canvas.SetLeft(add, width - 38); Canvas.SetTop(add, 9);
            canvas.Children.Add(add);
            overview.Content = canvas;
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
            scale.ScaleX = content.ActualWidth / face.Width; scale.ScaleY = content.ActualHeight / face.Height;
            move.X = -at.X; move.Y = -at.Y;
            Anim.To(scale, ScaleTransform.ScaleXProperty, scale.ScaleX, ZoomTime, spring, 1);
            Anim.To(scale, ScaleTransform.ScaleYProperty, scale.ScaleY, ZoomTime, spring, 1);
            Anim.To(move, TranslateTransform.XProperty, move.X, ZoomTime, spring, 0);
            Anim.To(move, TranslateTransform.YProperty, move.Y, ZoomTime, spring, 0);
            await Task.Delay((int)(ZoomTime * 1000));
            overviewBusy = false;
            Select(tab);
        }
    }
}
