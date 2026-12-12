using System.Linq;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Data;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace MacExplorer
{
    /// <summary>Значки-шаблоны: файл из папки Icons перекрашивается по прозрачности, иначе простой векторный знак.</summary>
    static class Glyphs
    {
        public const string Left = "M5.5,0.5 L1,5.5 L5.5,10.5";
        public const string Right = "M1,0.5 L5.5,5.5 L1,10.5";
        public const string Down = "M0.5,0.5 L4,4 L7.5,0.5";
        public const string Grid = "M0,0 h3 v3 h-3 Z M5.5,0 h3 v3 h-3 Z M11,0 h3 v3 h-3 Z M0,7 h3 v3 h-3 Z M5.5,7 h3 v3 h-3 Z M11,7 h3 v3 h-3 Z";
        public const string Lines = "M0,0.5 H13 M0,3.8 H13 M0,7.1 H13 M0,10.4 H13";
        public const string ColumnsView = "M0.5,0.5 h15 v10 h-15 Z M5.5,0.5 v10 M10.5,0.5 v10";
        public const string Gallery = "M1.5,0.5 h11 v7 h-11 Z M0,11 h2.2 M3.9,11 h2.2 M7.8,11 h2.2 M11.7,11 h2.2";
        public const string Arrange = "M0,0.5 h14 M0.5,3 h3 v3 h-3 Z M5.5,3 h3 v3 h-3 Z M10.5,3 h3 v3 h-3 Z M0,8.5 h14 M0.5,11 h3 v3 h-3 Z M5.5,11 h3 v3 h-3 Z M10.5,11 h3 v3 h-3 Z";
        public const string Gear = "F1 M6,0 h2 l0.4,1.9 1.3,0.55 1.65,-1.05 1.4,1.4 -1.05,1.65 0.55,1.3 1.9,0.4 v2 l-1.9,0.4 -0.55,1.3 1.05,1.65 -1.4,1.4 -1.65,-1.05 -1.3,0.55 -0.4,1.9 h-2 l-0.4,-1.9 -1.3,-0.55 -1.65,1.05 -1.4,-1.4 1.05,-1.65 -0.55,-1.3 -1.9,-0.4 v-2 l1.9,-0.4 0.55,-1.3 -1.05,-1.65 1.4,-1.4 1.65,1.05 1.3,-0.55 Z M7,4.8 a2.2,2.2 0 1 0 0.01,0 Z";
        public const string Share = "M3,5 H0.5 V14.5 H10.5 V5 H8 M5.5,9 V0.8 M3,3 L5.5,0.5 L8,3";
        public const string Tag = "M4,0.5 H14 Q15.5,0.5 15.5,2 V8 Q15.5,9.5 14,9.5 H4 L0.5,5 Z M4,5 h0.3";
        public const string Magnifier = "M5,0.6 a4.4,4.4 0 1 0 0.01,0 Z M8.2,8.2 L12,12";
        public const string Triangle = "M0,0 L8,4.5 L0,9 Z";
        public const string Home = "M1,8 L9,1 L17,8 M3,7 V17 H15 V7 M7,17 V11 H11 V17";
        public const string Folder = "M1,3.5 H7 L8.5,5 H17 V15.5 H1 Z M1,7 H17";
        public const string Disk = "M2,3 H16 V15 H2 Z M2,11 H16 M12,13 h2";

        public static FrameworkElement Make(string data, double w, double h, bool fill, double thickness, params string[] files)
        {
            var img = files.Select(Assets.FindFile).FirstOrDefault(i => i != null)
                ?? files.Select(n => Assets.Embedded(n)).FirstOrDefault(i => i != null);
            if (img != null)
            {
                // мелкие шаблоны Catalina (@2x) показываем в их родном размере
                if (img is BitmapSource b && b.PixelWidth <= 40) { w = b.PixelWidth / 2.0; h = b.PixelHeight / 2.0; }
                var r = new Rectangle { Width = w, Height = h, OpacityMask = new ImageBrush(img) { Stretch = Stretch.Uniform } };
                Follow(r, Shape.FillProperty);
                return r;
            }
            var p = new Path { Data = Geometry.Parse(data), Width = w, Height = h, Stretch = Stretch.Uniform, StrokeLineJoin = PenLineJoin.Round };
            if (fill) Follow(p, Shape.FillProperty);
            else { p.StrokeThickness = thickness; Follow(p, Shape.StrokeProperty); }
            return p;
        }

        static void Follow(Shape s, DependencyProperty dp) =>
            s.SetBinding(dp, new Binding("Foreground") { RelativeSource = new RelativeSource(RelativeSourceMode.FindAncestor, typeof(Control), 1) });

        public static FrameworkElement WithChevron(FrameworkElement glyph)
        {
            var p = new StackPanel { Orientation = Orientation.Horizontal };
            p.Children.Add(glyph);
            var c = Make(Down, 8, 4.5, false, 1.4);
            c.Margin = new Thickness(7, 1, 0, 0);
            p.Children.Add(c);
            return p;
        }
    }
}
