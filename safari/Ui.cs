using System;
using System.Collections.Generic;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Input;
using System.Windows.Markup;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;
using System.Windows.Shell;

namespace MacSafari
{
    /// <summary>
    /// Картинка элемента управления из SystemAppearance.car (2x), растянутая «девятью кусками»:
    /// углы и тени остаются как есть, тянется только середина.
    /// </summary>
    sealed class Slice : FrameworkElement
    {
        static readonly Dictionary<string, BitmapSource> cache = new Dictionary<string, BitmapSource>();
        string name;
        public string Source { get => name; set { if (name == value) return; name = value; InvalidateVisual(); } }

        public Slice(string source) { name = source; IsHitTestVisible = false; }

        protected override void OnRender(DrawingContext dc)
        {
            if (ActualWidth < 1 || ActualHeight < 1) return;
            // прозрачные поля исходной картинки (в точках): видимая часть ложится ровно в размер элемента
            bool field = name.StartsWith("field");
            double side = field ? 0.5 : 1.5, top = field ? 0.5 : 1.5, bottom = field ? 2 : 3;
            int w = (int)Math.Round((ActualWidth + 2 * side) * 2), h = (int)Math.Round((ActualHeight + top + bottom) * 2);
            dc.DrawImage(Render(name, w, h), new Rect(-side, -top, w / 2.0, h / 2.0));
        }

        static BitmapSource Render(string name, int w, int h)
        {
            var key = name + " " + w + "x" + h;
            if (cache.TryGetValue(key, out var done)) return done;
            var src = new FormatConvertedBitmap((BitmapSource)Ui.Image(name), PixelFormats.Bgra32, null, 0);
            int sw = src.PixelWidth, sh = src.PixelHeight, c = 12;
            var from = new byte[sw * sh * 4];
            src.CopyPixels(from, sw * 4, 0);
            var to = new byte[w * h * 4];
            int Map(int x, int size, int source)
            {
                int edge = Math.Min(c, Math.Min(source / 2 - 1, size / 2));
                if (x < edge) return x;
                if (x >= size - edge) return source - (size - x);
                return Math.Min(source - edge - 1, edge + (int)((x - edge + 0.5) * (source - 2 * edge) / (size - 2 * edge)));
            }
            for (int y = 0; y < h; y++)
            {
                int sy = Map(y, h, sh);
                for (int x = 0; x < w; x++) Buffer.BlockCopy(from, (sy * sw + Map(x, w, sw)) * 4, to, (y * w + x) * 4, 4);
            }
            var b = BitmapSource.Create(w, h, 96, 96, PixelFormats.Bgra32, null, to, w * 4);
            b.Freeze();
            if (cache.Count > 300) cache.Clear();
            return cache[key] = b;
        }
    }

    /// <summary>Кнопка тулбара Catalina: фон из прошивки, при нажатии — «вдавленный».</summary>
    sealed class MacButton : Button
    {
        public readonly Slice Back;
        public readonly Grid Body = new Grid();
        bool off;

        public MacButton(UIElement content, bool flat)
        {
            if (!flat) { Back = new Slice("btn_n"); Body.Children.Add(Back); }
            if (content != null) Body.Children.Add(Centred(content));
            Content = Body;
            Loaded += (s, e) =>
            {
                var w = Window.GetWindow(this);
                if (w == null || Back == null) return;
                w.Activated += (a, b) => { off = false; Update(); };
                w.Deactivated += (a, b) => { off = true; Update(); };
                off = !w.IsActive; Update();
            };
        }

        public void SetContent(UIElement content)
        {
            while (Body.Children.Count > (Back == null ? 0 : 1)) Body.Children.RemoveAt(Body.Children.Count - 1);
            Body.Children.Add(Centred(content));
        }

        static UIElement Centred(UIElement content)
        {
            if (content is TextBlock t) t.HorizontalAlignment = HorizontalAlignment.Center;
            return content;
        }

        void Update() { if (Back != null) Back.Source = IsPressed ? "btn_p" : off ? "field_off" : "field_n"; }

        protected override void OnIsPressedChanged(DependencyPropertyChangedEventArgs e)
        {
            base.OnIsPressedChanged(e);
            Update();
        }
    }

    static class Ui
    {
        public static readonly FontFamily Font = new FontFamily(new Uri("pack://application:,,,/"), "./res/#System Font, Segoe UI");
        static readonly Dictionary<string, ImageSource> images = new Dictionary<string, ImageSource>();

        // цвета из таблицы COLORS системного оформления
        public static readonly SolidColorBrush Label = Rgb(0xD8000000), Secondary = Rgb(0x7F000000), Tertiary = Rgb(0x3F000000),
            Highlight = Rgb(0xFF4277F4), Focus = Rgb(0xFF3B99FC), Window_ = Rgb(0xFFECECEC), Link = Rgb(0xFF0068DA);

        public static SolidColorBrush Rgb(uint argb)
        {
            var b = new SolidColorBrush(Color.FromArgb((byte)(argb >> 24), (byte)(argb >> 16), (byte)(argb >> 8), (byte)argb));
            b.Freeze();
            return b;
        }

        public static ImageSource Image(string name)
        {
            if (images.TryGetValue(name, out var i)) return i;
            using (var s = typeof(Ui).Assembly.GetManifestResourceStream(name + ".png"))
            {
                var b = new BitmapImage();
                b.BeginInit(); b.CacheOption = BitmapCacheOption.OnLoad; b.StreamSource = s; b.EndInit(); b.Freeze();
                return images[name] = b;
            }
        }

        /// <summary>Catalog image at 2x: shown at half its pixel size.</summary>
        public static Image Icon(string name, double opacity = 0.65)
        {
            var src = (BitmapSource)Image(name);
            return new Image { Source = src, Width = src.PixelWidth / 2.0, Height = src.PixelHeight / 2.0, Opacity = opacity, Stretch = Stretch.Uniform, IsHitTestVisible = false, VerticalAlignment = VerticalAlignment.Center, HorizontalAlignment = HorizontalAlignment.Center };
        }

        /// <summary>Значок-шаблон, залитый цветом (синий динамик, включённый Reader).</summary>
        /// <summary>Тот же значок, но белый — для тёмного поля частного окна.</summary>
        public static Image White(Image icon)
        {
            var src = new FormatConvertedBitmap((BitmapSource)icon.Source, PixelFormats.Bgra32, null, 0);
            var data = new byte[src.PixelWidth * src.PixelHeight * 4];
            src.CopyPixels(data, src.PixelWidth * 4, 0);
            for (int i = 0; i < data.Length; i += 4) data[i] = data[i + 1] = data[i + 2] = 255;
            var white = BitmapSource.Create(src.PixelWidth, src.PixelHeight, 96, 96, PixelFormats.Bgra32, null, data, src.PixelWidth * 4);
            white.Freeze();
            icon.Source = white;
            icon.Opacity = Math.Min(1, icon.Opacity + 0.2);
            return icon;
        }

        public static FrameworkElement Tint(string name, Brush color, double width, double height) =>
            new System.Windows.Shapes.Rectangle { Width = width, Height = height, Fill = color, OpacityMask = new ImageBrush(Image(name)) { Stretch = Stretch.Uniform }, IsHitTestVisible = false, VerticalAlignment = VerticalAlignment.Center, HorizontalAlignment = HorizontalAlignment.Center };

        static readonly ControlTemplate buttonTemplate = (ControlTemplate)XamlReader.Parse(
            "<ControlTemplate xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' TargetType='Button'>" +
            "<Border Background='{TemplateBinding Background}' CornerRadius='4'><ContentPresenter Margin='{TemplateBinding Padding}'/></Border>" +
            "<ControlTemplate.Triggers><Trigger Property='IsEnabled' Value='False'><Setter Property='Opacity' Value='0.45'/></Trigger></ControlTemplate.Triggers></ControlTemplate>");

        public static MacButton Button(UIElement content, double width, Action click, string tip = null, bool flat = false)
        {
            var b = new MacButton(content, flat)
            {
                Template = buttonTemplate, Width = width, Height = 22, Focusable = false, Padding = new Thickness(0),
                Background = Brushes.Transparent, ToolTip = tip, VerticalAlignment = VerticalAlignment.Center
            };
            WindowChrome.SetIsHitTestVisibleInChrome(b, true);
            if (click != null) b.Click += (s, e) => click();
            return b;
        }

        public static TextBlock Text(string text, double size = 13, Brush color = null, bool bold = false)
        {
            return new TextBlock
            {
                Text = text, FontSize = size, Foreground = color ?? Label, FontWeight = bold ? FontWeights.Bold : FontWeights.Normal,
                TextTrimming = TextTrimming.CharacterEllipsis, VerticalAlignment = VerticalAlignment.Center
            };
        }

        // ---- меню как в macOS: скруглённое, полупрозрачное, синяя подсветка

        const string Ns = "xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml'";
        static readonly ResourceDictionary menuStyles = (ResourceDictionary)XamlReader.Parse(
            "<ResourceDictionary " + Ns + ">" +
            "<Style x:Key='menu' TargetType='ContextMenu'><Setter Property='HasDropShadow' Value='False'/><Setter Property='Template'><Setter.Value><ControlTemplate TargetType='ContextMenu'>" +
            "<Border Margin='12,4,12,16' Background='#F2ECECEC' CornerRadius='5' BorderBrush='#33000000' BorderThickness='0.5' Padding='0,4'>" +
            "<Border.Effect><DropShadowEffect BlurRadius='16' ShadowDepth='4' Direction='270' Opacity='0.3'/></Border.Effect><ItemsPresenter/></Border></ControlTemplate></Setter.Value></Setter></Style>" +
            "<Style x:Key='item' TargetType='MenuItem'><Setter Property='Foreground' Value='#D8000000'/><Setter Property='Template'><Setter.Value><ControlTemplate TargetType='MenuItem'>" +
            "<Border x:Name='b' Height='19' Background='Transparent'><Grid><TextBlock x:Name='c' Text='✓' Margin='6,0,0,0' VerticalAlignment='Center' Visibility='Hidden'/>" +
            "<ContentPresenter ContentSource='Header' Margin='21,0,21,0' VerticalAlignment='Center'/></Grid></Border>" +
            "<ControlTemplate.Triggers><Trigger Property='IsChecked' Value='True'><Setter TargetName='c' Property='Visibility' Value='Visible'/></Trigger>" +
            "<Trigger Property='IsHighlighted' Value='True'><Setter TargetName='b' Property='Background' Value='#4277F4'/><Setter Property='Foreground' Value='White'/></Trigger>" +
            "<Trigger Property='IsEnabled' Value='False'><Setter Property='Foreground' Value='#3F000000'/></Trigger></ControlTemplate.Triggers></ControlTemplate></Setter.Value></Setter></Style>" +
            "<Style x:Key='line' TargetType='Separator'><Setter Property='Template'><Setter.Value><ControlTemplate TargetType='Separator'><Rectangle Height='1' Margin='0,5' Fill='#19000000'/></ControlTemplate></Setter.Value></Setter></Style>" +
            "</ResourceDictionary>");

        public static ContextMenu Menu(params (string Text, Action Run)?[] items)
        {
            var m = new ContextMenu { FontFamily = Font, FontSize = 14, Style = (Style)menuStyles["menu"] };
            foreach (var i in items)
            {
                if (i == null) { m.Items.Add(new Separator { Style = (Style)menuStyles["line"] }); continue; }
                var run = i.Value.Run;
                var mi = new MenuItem { Header = i.Value.Text.Replace("_", "__"), IsEnabled = run != null, Style = (Style)menuStyles["item"] };
                mi.Click += (s, e) => run();
                m.Items.Add(mi);
            }
            m.Opened += (s, e) => Anim.FadeIn(m, 0.08);
            return m;
        }

        public static void ShowMenu(ContextMenu m, UIElement under)
        {
            m.PlacementTarget = under; m.Placement = PlacementMode.Bottom; m.HorizontalOffset = -12; m.VerticalOffset = -2; m.IsOpen = true;
        }

        /// <summary>Тонкая полоса прокрутки, как «оверлейная» в macOS.</summary>
        public static readonly Style ThinScroll = (Style)XamlReader.Parse(
            "<Style " + Ns + " TargetType='ScrollBar'><Setter Property='Width' Value='11'/><Setter Property='MinWidth' Value='11'/><Setter Property='Template'><Setter.Value><ControlTemplate TargetType='ScrollBar'>" +
            "<Grid Background='Transparent'><Track x:Name='PART_Track' IsDirectionReversed='True'><Track.Thumb><Thumb><Thumb.Template><ControlTemplate TargetType='Thumb'>" +
            "<Border Width='7' CornerRadius='3.5' Background='#66000000' Margin='0,2'/></ControlTemplate></Thumb.Template></Thumb></Track.Thumb></Track></Grid></ControlTemplate></Setter.Value></Setter></Style>");

        public static ScrollViewer Scroll(UIElement content = null)
        {
            var s = new ScrollViewer { VerticalScrollBarVisibility = ScrollBarVisibility.Auto, Content = content };
            s.Resources[typeof(ScrollBar)] = ThinScroll;
            return s;
        }

        /// <summary>Close, minimize and zoom: картинки из Catalina, центры в 19, 39 и 59 точках от края.</summary>
        public static StackPanel TrafficLights(Window window)
        {
            var row = new StackPanel { Orientation = Orientation.Horizontal, VerticalAlignment = VerticalAlignment.Center, Background = Brushes.Transparent, Margin = new Thickness(11, 0, 0, 0) };
            WindowChrome.SetIsHitTestVisibleInChrome(row, true);
            var dots = new List<(Image Picture, string Name)>();
            Image pressed = null;
            bool over = false;
            void Paint()
            {
                foreach (var d in dots)
                    d.Picture.Source = Ui.Image(d.Picture == pressed ? "tl_" + d.Name + "_p" : over ? "tl_" + d.Name + "_h" : window.IsActive ? "tl_" + d.Name + "_n" : "tl_off");
            }
            void Add(string name, Action act)
            {
                var i = new Image { Width = 16, Height = 16, Margin = new Thickness(0, 0, 4, 0) };
                i.MouseLeftButtonDown += (s, e) => { e.Handled = true; pressed = i; i.CaptureMouse(); Paint(); };
                i.MouseLeftButtonUp += (s, e) =>
                {
                    var p = e.GetPosition(i);
                    var inside = pressed == i && p.X >= 0 && p.Y >= 0 && p.X <= 16 && p.Y <= 16;
                    pressed = null; i.ReleaseMouseCapture(); Paint();
                    if (inside) act();
                };
                row.Children.Add(i);
                dots.Add((i, name));
            }
            Add("close", window.Close);
            Add("min", () => window.WindowState = WindowState.Minimized);
            Add("zoom", () => window.WindowState = window.WindowState == WindowState.Maximized ? WindowState.Normal : WindowState.Maximized);
            row.MouseEnter += (s, e) => { over = true; Paint(); };
            row.MouseLeave += (s, e) => { over = false; Paint(); };
            window.Activated += (s, e) => Paint();
            window.Deactivated += (s, e) => Paint();
            Paint();
            return row;
        }
    }
}
