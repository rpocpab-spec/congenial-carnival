using System;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;

namespace MacSafari
{
    /// <summary>
    /// Переход с полупрозрачной начальной страницы на сайт. Сайт грузится и рисуется за краем окна, пока видна
    /// начальная страница; потом его снимок плавно проступает поверх неё, и только после этого на это место
    /// встаёт настоящая страница. Окно страницы (WebView2) само прозрачным быть не умеет, поэтому так.
    /// </summary>
    public partial class BrowserWindow
    {
        const double VeilTime = 0.45;
        internal readonly Image dissolve = new Image { Stretch = Stretch.Fill, IsHitTestVisible = false, Visibility = Visibility.Collapsed };
        internal ImageSource lastDissolve;

        /// <summary>Убирает окно страницы за край, не меняя его размера, — так оно продолжает рисовать.</summary>
        void Park(Tab t, bool away)
        {
            var w = content.ActualWidth + 3000;
            var margin = away ? new Thickness(-w, 0, w, 0) : new Thickness(0);
            if (t.View.Margin != margin) t.View.Margin = margin;
        }

        async void Veil(Tab t)
        {
            var started = DateTime.UtcNow;
            double loaded = -1;
            bool complete = false;
            t.Ready = done => { if (loaded < 0) loaded = (DateTime.UtcNow - started).TotalSeconds; complete |= done; };

            // ждём загрузки: законченной, либо разобранной и успевшей нарисоваться; долгий сайт не прячем вечно
            while (tabs.Contains(t))
            {
                var passed = (DateTime.UtcNow - started).TotalSeconds;
                if (complete || loaded >= 0 && passed - loaded > 0.7 || passed > 4) break;
                await Task.Delay(30);
            }
            await Task.Delay(150);
            t.Ready = null;

            if (tabs.Contains(t) && current == t && t.Core != null && overview.Visibility != Visibility.Visible)
            {
                var picture = await CaptureAsync(t, 1500, true);
                if (picture != null && current == t)
                {
                    lastDissolve = picture;
                    dissolve.Tag = t;
                    dissolve.Source = picture;
                    dissolve.Opacity = 0;
                    dissolve.Visibility = Visibility.Visible;
                    Anim.To(dissolve, OpacityProperty, 1, VeilTime, null, null, 0);
                    await Task.Delay((int)(VeilTime * 1000) + 30);
                }
            }
            t.Veiled = false;
            if (current == t) Refresh(t);
            // снимок держим ещё миг, пока настоящая страница не встала на место
            await Task.Delay(150);
            if (dissolve.Tag == t) { dissolve.Visibility = Visibility.Collapsed; dissolve.Source = null; dissolve.Tag = null; }
        }
    }
}
