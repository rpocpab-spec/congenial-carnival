using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Windows;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace MacExplorer
{
    /// <summary>Встроенные значки и шрифт.</summary>
    static class Assets
    {
        static readonly Dictionary<string, ImageSource> cache = new Dictionary<string, ImageSource>(StringComparer.OrdinalIgnoreCase);
        public static FontFamily Font = new FontFamily("Segoe UI");

        public static void Init()
        {
            try { using var screen = System.Drawing.Graphics.FromHwnd(IntPtr.Zero); Scale = screen.DpiX / 96.0; } catch { }
            LoadFont();
        }

        static void LoadFont() => Font = new FontFamily(new Uri("pack://application:,,,/"), "./Embedded/#System Font");

        /// <summary>Значок по имени из Catalina под размер pt точек: null, если такого нет.</summary>
        public static ImageSource Find(string name, double pt = 64) => Embedded(name, pt);

        public static double Scale = 1;
        static string[] resources;

        /// <summary>
        /// Встроенный значок. У Catalina для каждого размера своя отрисовка (файлы Имя-пиксели.png):
        /// берём подходящую и при необходимости уменьшаем ровно до нужных пикселей.
        /// </summary>
        public static ImageSource Embedded(string name, double pt = 0)
        {
            int px = (int)Math.Round(pt * Scale);
            var key = "@" + name + ":" + px;
            if (cache.TryGetValue(key, out var img)) return img;
            if (resources == null) resources = typeof(Assets).Assembly.GetManifestResourceNames();
            var sizes = resources.Where(r => r.StartsWith(name + "-", StringComparison.Ordinal) && r.EndsWith(".png"))
                .Select(r => int.Parse(r.Substring(name.Length + 1, r.Length - name.Length - 5))).OrderBy(n => n).ToList();
            string file = name + ".png";
            if (sizes.Count > 0) file = name + "-" + (px > 0 && sizes.Any(n => n >= px) ? sizes.First(n => n >= px) : sizes.Last()) + ".png";
            using var stream = typeof(Assets).Assembly.GetManifestResourceStream(file);
            if (stream == null) return null;
            var copy = new MemoryStream();
            stream.CopyTo(copy);
            var bitmap = (BitmapSource)Decode(copy.ToArray());
            if (px > 0 && bitmap.PixelWidth > px) bitmap = Shrink(bitmap, px);
            return cache[key] = bitmap;
        }

        /// <summary>Уменьшение усреднением по площади (в предумноженной альфе) - без ряби тонких линий.</summary>
        static BitmapSource Shrink(BitmapSource source, int px)
        {
            var src = new FormatConvertedBitmap(source, PixelFormats.Pbgra32, null, 0);
            int w = src.PixelWidth, h = src.PixelHeight, th = Math.Max(1, (int)Math.Round((double)h * px / w));
            var a = new byte[w * h * 4];
            src.CopyPixels(a, w * 4, 0);
            var o = new byte[px * th * 4];
            double fx = (double)w / px, fy = (double)h / th;
            var sum = new double[4];
            for (int y = 0; y < th; y++)
                for (int x = 0; x < px; x++)
                {
                    Array.Clear(sum, 0, 4);
                    double x0 = x * fx, x1 = x0 + fx, y0 = y * fy, y1 = y0 + fy;
                    for (int j = (int)y0; j < h && j < y1; j++)
                    {
                        double wy = Math.Min(j + 1, y1) - Math.Max(j, y0);
                        for (int i = (int)x0; i < w && i < x1; i++)
                        {
                            double k = wy * (Math.Min(i + 1, x1) - Math.Max(i, x0));
                            for (int c = 0; c < 4; c++) sum[c] += k * a[(j * w + i) * 4 + c];
                        }
                    }
                    for (int c = 0; c < 4; c++) o[(y * px + x) * 4 + c] = (byte)Math.Min(255, sum[c] / (fx * fy) + 0.5);
                }
            var result = BitmapSource.Create(px, th, 96, 96, PixelFormats.Pbgra32, null, o, px * 4);
            result.Freeze();
            return result;
        }

        public static ImageSource Icon(string name, string fallback, double pt = 64)
        {
            return Find(name, pt) ?? Fallback(fallback);
        }

        static ImageSource Decode(byte[] data)
        {
            var d = BitmapDecoder.Create(new MemoryStream(data), BitmapCreateOptions.None, BitmapCacheOption.OnLoad);
            var frame = d.Frames.OrderByDescending(f => f.PixelWidth).First();
            frame.Freeze();
            return frame;
        }

        // Простые собственные заглушки, если значка нет.
        static ImageSource Fallback(string kind)
        {
            var key = "#" + kind;
            if (cache.TryGetValue(key, out var img)) return img;
            var g = new DrawingGroup();
            var gray = new Pen(new SolidColorBrush(Color.FromRgb(0x77, 0x77, 0x77)), 1.5);
            g.Children.Add(new GeometryDrawing(Brushes.Transparent, null, new RectangleGeometry(new Rect(0, 0, 32, 32))));
            if (kind == "folder")
                g.Children.Add(new GeometryDrawing(new SolidColorBrush(Color.FromRgb(0x6C, 0xC0, 0xEA)), null, Geometry.Parse("M2,6 L12,6 L15,9 L30,9 L30,27 L2,27 Z")));
            else if (kind == "disk")
                g.Children.Add(new GeometryDrawing(Brushes.Gainsboro, gray, Geometry.Parse("M4,9 L28,9 L28,23 L4,23 Z M21,18 L24,18")));
            else
                g.Children.Add(new GeometryDrawing(Brushes.White, gray, Geometry.Parse("M7,2 L20,2 L26,8 L26,30 L7,30 Z M20,2 L20,8 L26,8")));
            var di = new DrawingImage(g);
            di.Freeze();
            cache[key] = di;
            return di;
        }
    }
}
