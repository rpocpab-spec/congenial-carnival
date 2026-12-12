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
    static class Ui
    {
        public static readonly FontFamily Font = new FontFamily(new Uri("pack://application:,,,/"), "./res/#System Font, Segoe UI");
        static readonly Dictionary<string, ImageSource> images = new Dictionary<string, ImageSource>();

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
        public static Image Icon(string name, double opacity = 0.7)
        {
            var src = (BitmapSource)Image(name);
            return new Image { Source = src, Width = src.PixelWidth / 2.0, Height = src.PixelHeight / 2.0, Opacity = opacity, Stretch = Stretch.Uniform, IsHitTestVisible = false };
        }

        public static Path Glyph(string data, double opacity = 0.7, bool fill = false)
        {
            return new Path
            {
                Data = Geometry.Parse(data), IsHitTestVisible = false, Opacity = opacity,
                Stroke = fill ? null : Brushes.Black, Fill = fill ? Brushes.Black : null, StrokeThickness = 1.3,
                HorizontalAlignment = HorizontalAlignment.Center, VerticalAlignment = VerticalAlignment.Center
            };
        }

        static readonly ControlTemplate buttonTemplate = (ControlTemplate)XamlReader.Parse(
            "<ControlTemplate xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation' xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml' TargetType='Button'>" +
            "<Border x:Name='b' Background='{TemplateBinding Background}' BorderBrush='{TemplateBinding BorderBrush}' BorderThickness='{TemplateBinding BorderThickness}' CornerRadius='4'>" +
            "<ContentPresenter HorizontalAlignment='Center' VerticalAlignment='Center' Margin='{TemplateBinding Padding}'/></Border>" +
            "<ControlTemplate.Triggers><Trigger Property='IsPressed' Value='True'><Setter TargetName='b' Property='Background' Value='#C4C2C4'/></Trigger>" +
            "<Trigger Property='IsEnabled' Value='False'><Setter Property='Opacity' Value='0.4'/></Trigger></ControlTemplate.Triggers></ControlTemplate>");

        /// <summary>Toolbar button of Catalina: white, hairline border, darker bottom edge.</summary>
        public static Button Button(UIElement content, double width, Action click, string tip = null, bool flat = false)
        {
            var b = new Button
            {
                Template = buttonTemplate, Content = content, Width = width, Height = 22, Focusable = false, Padding = new Thickness(0),
                Background = flat ? Brushes.Transparent : Rgb(0xFFFFFFFF), BorderBrush = flat ? Brushes.Transparent : Rgb(0x30000000),
                BorderThickness = new Thickness(0.5, 0.5, 0.5, flat ? 0.5 : 1), ToolTip = tip, VerticalAlignment = VerticalAlignment.Center
            };
            WindowChrome.SetIsHitTestVisibleInChrome(b, true);
            if (click != null) b.Click += (s, e) => click();
            return b;
        }

        public static TextBlock Text(string text, double size = 13, Brush color = null, bool bold = false)
        {
            return new TextBlock
            {
                Text = text, FontSize = size, Foreground = color ?? Rgb(0xD8000000), FontWeight = bold ? FontWeights.Bold : FontWeights.Normal,
                TextTrimming = TextTrimming.CharacterEllipsis, VerticalAlignment = VerticalAlignment.Center
            };
        }

        public static ContextMenu Menu(params (string Text, Action Run)?[] items)
        {
            var m = new ContextMenu { FontFamily = Font, FontSize = 13 };
            foreach (var i in items)
            {
                if (i == null) { m.Items.Add(new Separator()); continue; }
                var mi = new MenuItem { Header = i.Value.Text, IsEnabled = i.Value.Run != null };
                var run = i.Value.Run;
                mi.Click += (s, e) => run();
                m.Items.Add(mi);
            }
            return m;
        }

        /// <summary>Close, minimize and zoom as in Catalina.</summary>
        public static StackPanel TrafficLights(Window window)
        {
            var row = new StackPanel { Orientation = Orientation.Horizontal, VerticalAlignment = VerticalAlignment.Center, Background = Brushes.Transparent, Margin = new Thickness(12, 0, 0, 0) };
            WindowChrome.SetIsHitTestVisibleInChrome(row, true);
            var dots = new List<(Ellipse Dot, Path Sign, Brush Color)>();
            void Add(uint color, string sign, Action act)
            {
                var cell = new Grid { Width = 12, Height = 12, Margin = new Thickness(0, 0, 8, 0) };
                var dot = new Ellipse { Stroke = Rgb(0x20000000), StrokeThickness = 0.5 };
                var path = new Path { Data = Geometry.Parse(sign), Stroke = Rgb(0x80000000), StrokeThickness = 1.3, IsHitTestVisible = false, Visibility = Visibility.Hidden };
                cell.Children.Add(dot); cell.Children.Add(path);
                dot.MouseLeftButtonUp += (s, e) => act();
                row.Children.Add(cell);
                dots.Add((dot, path, Rgb(color)));
            }
            Add(0xFFFF5F57, "M3.5,3.5 L8.5,8.5 M8.5,3.5 L3.5,8.5", window.Close);
            Add(0xFFFEBC2E, "M2.5,6 L9.5,6", () => window.WindowState = WindowState.Minimized);
            Add(0xFF28C840, "M2.5,6 L9.5,6 M6,2.5 L6,9.5", () => window.WindowState = window.WindowState == WindowState.Maximized ? WindowState.Normal : WindowState.Maximized);
            void Paint()
            {
                foreach (var d in dots) d.Dot.Fill = window.IsActive || row.IsMouseOver ? d.Color : Rgb(0xFFD5D5D5);
            }
            row.MouseEnter += (s, e) => { foreach (var d in dots) d.Sign.Visibility = Visibility.Visible; Paint(); };
            row.MouseLeave += (s, e) => { foreach (var d in dots) d.Sign.Visibility = Visibility.Hidden; Paint(); };
            window.Activated += (s, e) => Paint();
            window.Deactivated += (s, e) => Paint();
            Paint();
            return row;
        }
    }
}
