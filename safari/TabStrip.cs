using System;
using System.Collections.Generic;
using System.Linq;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Shell;

namespace MacSafari
{
    /// <summary>
    /// Строка вкладок: вкладки равной ширины (не уже 120, дальше стопкой), закреплённые по 36.
    /// Открытие, закрытие и перестановка анимируются, вкладку можно тащить мышью и оторвать в новое окно.
    /// </summary>
    sealed class TabStrip : Canvas
    {
        const double PinnedWidth = 36, MinWidth_ = 120, Move = 0.2, Hover = 0.16;
        readonly BrowserWindow window;
        readonly Dictionary<Tab, Cell> cells = new Dictionary<Tab, Cell>();
        Tab dragged;
        double grab, dragX, scroll;
        bool dragging;
        Point down;
        double frozen; // ширина вкладок не меняется, пока мышь над строкой после закрытия крестиком

        static Brush Gradient(byte top, byte bottom)
        {
            var b = new LinearGradientBrush(Color.FromRgb(top, top, top), Color.FromRgb(bottom, bottom, bottom), 90);
            b.Freeze();
            return b;
        }
        internal static readonly Brush ActiveFill = Gradient(0xCF, 0xC7), InactiveFill = Gradient(0xB7, 0xB0);

        public TabStrip(BrowserWindow window)
        {
            this.window = window;
            ClipToBounds = true;
            Background = Brushes.Transparent;
            WindowChrome.SetIsHitTestVisibleInChrome(this, true);
            SizeChanged += (s, e) => Arrange_(window.tabsAnimate && cells.Values.Any(c => c.Fresh));
            MouseLeave += (s, e) => { if (frozen > 0 && !dragging) { frozen = 0; Arrange_(true); } };
            MouseWheel += (s, e) => { scroll -= e.Delta / 2.0; Arrange_(true, false); };
        }

        sealed class Cell : Grid
        {
            public readonly Border Back = new Border { BorderThickness = new Thickness(1, 0, 0, 0), BorderBrush = Ui.Rgb(0xFFA4A4A4) };
            public readonly Border Front = new Border { Margin = new Thickness(1, 0, 0, 0), Opacity = 0, IsHitTestVisible = false };
            public readonly Border Shade = new Border { Background = Ui.Rgb(0x0F000000), Opacity = 0, IsHitTestVisible = false };
            public readonly TextBlock Title = Ui.Text("", 12);
            public readonly Image Favicon = new Image { Width = 16, Height = 16, Margin = new Thickness(0, 0, 5, 0) };
            // звёздочка у вкладки начальной страницы («☆ Избранное»)
            public readonly System.Windows.Shapes.Path Star = new System.Windows.Shapes.Path
            {
                Data = Geometry.Parse("M6,0.6 L7.6,4.3 L11.6,4.6 L8.6,7.3 L9.5,11.2 L6,9.1 L2.5,11.2 L3.4,7.3 L0.4,4.6 L4.4,4.3 Z"),
                Width = 12, Height = 12, StrokeThickness = 1, StrokeLineJoin = PenLineJoin.Round, Margin = new Thickness(0, 0, 6, 0), VerticalAlignment = VerticalAlignment.Center
            };
            public readonly DockPanel Middle = new DockPanel { HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center, IsHitTestVisible = false };
            public MacButton Close, Sound;
            public bool Fresh = true;
        }

        Cell Make(Tab t)
        {
            var c = new Cell { Height = 23 };
            c.Children.Add(c.Back);
            c.Children.Add(c.Front);
            c.Children.Add(c.Shade);
            c.Middle.Children.Add(c.Star); c.Middle.Children.Add(c.Favicon); c.Middle.Children.Add(c.Title);
            c.Children.Add(c.Middle);
            c.Close = Ui.Button(Ui.Icon("TabCloseButton", 0.6), 16, () => { frozen = c.Width; window.CloseTab(t); }, null, true);
            c.Close.Height = 16; c.Close.HorizontalAlignment = HorizontalAlignment.Left; c.Close.Margin = new Thickness(4, 0, 0, 0);
            c.Close.Opacity = 0; c.Close.IsHitTestVisible = false;
            c.Close.Clip = new RectangleGeometry(new Rect(0, 0, 16, 16), 3, 3);
            c.Close.MouseEnter += (s, e) => c.Close.Background = Ui.Rgb(0x26000000);
            c.Close.MouseLeave += (s, e) => c.Close.Background = Brushes.Transparent;
            c.Children.Add(c.Close);
            c.Sound = Ui.Button(null, 18, () => { if (t.Core != null) t.Core.IsMuted = !t.Core.IsMuted; }, null, true);
            c.Sound.Height = 16; c.Sound.HorizontalAlignment = HorizontalAlignment.Right; c.Sound.Margin = new Thickness(0, 0, 5, 0);
            c.Children.Add(c.Sound);
            c.MouseEnter += (s, e) =>
            {
                if (dragging) return;
                if (!t.Pinned) { c.Close.IsHitTestVisible = true; Anim.To(c.Close, OpacityProperty, 1, Hover); }
                if (t != window.current) Anim.To(c.Shade, OpacityProperty, 1, Hover);
            };
            c.MouseLeave += (s, e) =>
            {
                c.Close.IsHitTestVisible = false;
                Anim.To(c.Close, OpacityProperty, 0, Hover);
                Anim.To(c.Shade, OpacityProperty, 0, Hover);
            };
            c.MouseLeftButtonDown += (s, e) =>
            {
                e.Handled = true;
                window.Select(t);
                dragged = t; dragging = false;
                down = e.GetPosition(this);
                grab = down.X - GetLeft(c);
                c.CaptureMouse();
            };
            c.MouseMove += (s, e) =>
            {
                if (dragged != t || e.LeftButton != MouseButtonState.Pressed) return;
                var p = e.GetPosition(this);
                if (!dragging && Math.Abs(p.X - down.X) < 4 && Math.Abs(p.Y - down.Y) < 8) return;
                dragging = true;
                dragX = Math.Max(0, Math.Min(ActualWidth - c.Width, p.X - grab));
                Anim.Set(c, LeftProperty, dragX);
                Reorder(t, dragX + c.Width / 2);
            };
            c.MouseLeftButtonUp += (s, e) =>
            {
                if (dragged != t) return;
                var p = e.GetPosition(this);
                var moved = dragging;
                dragged = null; dragging = false;
                c.ReleaseMouseCapture();
                // Safari отрывает вкладку, если увести её на 80 точек от строки
                if (moved && Math.Abs(p.Y - 12) > 80 && window.tabs.Count > 1) window.Detach(t);
                else { window.SavePinned(); Arrange_(true); }
            };
            c.MouseDown += (s, e) => { if (e.ChangedButton == MouseButton.Middle) { e.Handled = true; window.CloseTab(t); } };
            c.ContextMenuOpening += (s, e) =>
            {
                e.Handled = true;
                var m = Ui.Menu(
                    ("Новая вкладка", () => window.NewTab(null, true)),
                    null,
                    ("Закрыть вкладку", () => window.CloseTab(t)),
                    ("Закрыть другие вкладки", window.tabs.Count > 1 ? () => { foreach (var x in window.tabs.Where(x => x != t && !x.Pinned).ToList()) window.CloseTab(x); } : (Action)null),
                    null,
                    (t.Pinned ? "Открепить вкладку" : "Закрепить вкладку", () => window.TogglePin(t)),
                    ("Дублировать вкладку", () => window.NewTab(t.StartPage ? null : t.Url, true, t)),
                    ("Переместить вкладку в новое окно", window.tabs.Count > 1 ? () => window.Detach(t) : (Action)null),
                    (t.Core != null && t.Core.IsMuted ? "Включить звук на вкладке" : "Выключить звук на вкладке", t.Core == null ? (Action)null : () => t.Core.IsMuted = !t.Core.IsMuted));
                m.PlacementTarget = c; m.IsOpen = true;
            };
            return c;
        }

        void Reorder(Tab t, double centre)
        {
            var tabs = window.tabs;
            var others = tabs.Where(x => x != t).ToList();
            // закреплённые переставляются только среди закреплённых
            int low = t.Pinned ? 0 : others.Count(x => x.Pinned), high = t.Pinned ? others.Count(x => x.Pinned) : others.Count;
            int index = low;
            while (index < high && cells.TryGetValue(others[index], out var c) && centre > GetLeft(c) + c.Width / 2) index++;
            if (tabs.IndexOf(t) == index) return;
            tabs.Remove(t);
            tabs.Insert(index, t);
            Arrange_(true);
        }

        /// <summary>Строка скрыта: при следующем появлении разложить вкладки заново.</summary>
        public void Reset() { foreach (var c in cells.Values) c.Fresh = true; }

        public void Update(bool animate)
        {
            foreach (var gone in cells.Keys.Where(t => !window.tabs.Contains(t)).ToList()) { Children.Remove(cells[gone]); cells.Remove(gone); }
            foreach (var t in window.tabs)
                if (!cells.ContainsKey(t)) { var c = Make(t); cells[t] = c; Children.Add(c); }
            var active = Window.GetWindow(this)?.IsActive ?? true;
            foreach (var t in window.tabs)
            {
                var c = cells[t];
                var on = t == window.current;
                // цвета сняты с записи экрана Safari 13 на Catalina
                c.Back.Background = !active ? Ui.Rgb(0xFFE3E3E3) : InactiveFill;
                c.Front.Background = !active ? Ui.Rgb(0xFFF6F6F6) : ActiveFill;
                if (c.Fresh || !animate) Anim.Set(c.Front, OpacityProperty, on ? 1 : 0);
                else Anim.To(c.Front, OpacityProperty, on ? 1 : 0, 0.18);
                if (on) Anim.Set(c.Shade, OpacityProperty, 0);
                c.Title.Text = t.Pinned ? "" : t.Title;
                c.Title.Foreground = Ui.Rgb(!active ? 0x66000000 : on ? 0xE6000000 : 0xC0000000);
                c.Star.Stroke = c.Title.Foreground;
                c.Star.Visibility = t.StartPage && !t.Pinned ? Visibility.Visible : Visibility.Collapsed;
                c.Favicon.Source = t.StartPage ? null : t.Favicon;
                c.Favicon.Visibility = c.Favicon.Source != null ? Visibility.Visible : Visibility.Collapsed;
                c.Favicon.Margin = new Thickness(0, 0, t.Pinned ? 0 : 5, 0);
                if (t.Pinned && c.Favicon.Source == null) { var h = BrowserWindow.Host(t.Url); c.Title.Text = h.Length > 0 ? h.Substring(0, 1).ToUpper() : "•"; }
                c.ToolTip = t.Title;
                var audio = t.Core != null && (t.Core.IsDocumentPlayingAudio || t.Core.IsMuted) && !t.Pinned;
                c.Sound.Visibility = audio ? Visibility.Visible : Visibility.Collapsed;
                if (audio) { var i = Ui.Icon(t.Core.IsMuted ? "SoundOff" : "SoundOn"); i.Width = 15; i.Height = 12; c.Sound.SetContent(i); }
            }
            Arrange_(animate);
        }

        void Arrange_(bool animate, bool follow = true)
        {
            var tabs = window.tabs;
            double total = ActualWidth;
            if (total <= 0 || tabs.Count == 0 || tabs.Any(t => !cells.ContainsKey(t))) return;
            int pinned = tabs.Count(t => t.Pinned), normal = tabs.Count - pinned;
            double room = total - pinned * PinnedWidth;
            double width = normal == 0 ? 0 : Math.Max(MinWidth_, room / normal);
            if (frozen > 0 && normal > 0 && frozen * normal <= room) width = Math.Max(width > frozen ? frozen : width, MinWidth_);
            bool stacked = normal * width > room + 0.5;
            var currentIndex = tabs.IndexOf(window.current);
            // строка только что появилась: прежняя вкладка сжимается, а не прилетает справа вместе с новой
            bool appearing = tabs.All(t => cells[t].Fresh);
            if (stacked && follow && currentIndex >= pinned)
            {
                var x = (currentIndex - pinned) * width;
                if (x - scroll < 0) scroll = x;
                else if (x - scroll + width > room) scroll = x + width - room;
            }
            scroll = stacked ? Math.Max(0, Math.Min(scroll, normal * width - room)) : 0;

            for (int i = 0; i < tabs.Count; i++)
            {
                var t = tabs[i];
                var c = cells[t];
                double left, w;
                if (t.Pinned) { left = i * PinnedWidth; w = PinnedWidth; }
                else
                {
                    int n = i - pinned;
                    w = width;
                    left = pinned * PinnedWidth + n * width - scroll;
                    if (stacked)
                    {
                        // вкладки, не поместившиеся по краям, складываются стопкой
                        double low = pinned * PinnedWidth + Math.Min(n, 3) * 5, high = total - width - Math.Min(normal - 1 - n, 3) * 5;
                        left = Math.Max(low, Math.Min(high, left));
                    }
                }
                SetZIndex(c, t == window.current ? 1000 : stacked ? 500 - Math.Abs(i - currentIndex) : 0);
                if (t == dragged && dragging) { c.Width = w; continue; }
                if (c.Fresh)
                {
                    c.Fresh = false;
                    if (animate && tabs.Count > 1)
                    {
                        bool was = appearing && t != window.current && !t.Pinned;
                        Anim.Set(c, LeftProperty, was ? pinned * PinnedWidth : total);
                        c.Width = was ? room : 0;
                    }
                    else { Anim.Set(c, LeftProperty, left); c.Width = w; continue; }
                }
                if (animate)
                {
                    Anim.To(c, LeftProperty, left, Move);
                    Anim.To(c, WidthProperty, w, Move);
                }
                else { Anim.Set(c, LeftProperty, left); Anim.Set(c, WidthProperty, w); }
                c.Middle.Margin = new Thickness(t.Pinned ? 0 : 23, 0, t.Pinned ? 0 : 23, 0);
            }
            foreach (var c in cells.Values) c.Middle.Margin = new Thickness(c.Width <= PinnedWidth ? 0 : 23, 0, c.Width <= PinnedWidth ? 0 : 23, 0);
        }

        /// <summary>Где сейчас стоит вкладка (для проверок).</summary>
        internal Rect Place(Tab t) => new Rect(GetLeft(cells[t]), 0, cells[t].Width, 23);
    }
}
