using System;
using System.Linq;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;
using System.Windows.Threading;

namespace MacSafari
{
    /// <summary>
    /// Переход с полупрозрачной начальной страницы на сайт: пока сайт грузится, поверх начальной страницы
    /// плавно проступает белый лист, и только потом показывается сама страница. Без этого прозрачность
    /// пропадает одним скачком.
    /// </summary>
    public partial class BrowserWindow
    {
        const double VeilTime = 0.35;
        readonly Border veil = new Border { Background = Brushes.White, Opacity = 0, IsHitTestVisible = false, Visibility = Visibility.Collapsed };

        void Veil(Tab t)
        {
            t.Veiled = true;
            var shownAt = DateTime.UtcNow;
            bool loaded = false;
            var timer = new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(30) };
            t.Ready = () => loaded = true;
            timer.Tick += (s, e) =>
            {
                var passed = (DateTime.UtcNow - shownAt).TotalSeconds;
                // лист должен успеть проступить целиком; долго грузящийся сайт не держим под ним вечно
                if (passed < VeilTime || (!loaded && passed < 2.5) && tabs.Contains(t)) return;
                timer.Stop();
                t.Veiled = false;
                t.Ready = null;
                if (current == t) Refresh(t);
            };
            timer.Start();
            if (current == t)
            {
                Refresh(t);
                Anim.To(veil, OpacityProperty, 1, VeilTime, null, null, 0);
            }
        }
    }
}
