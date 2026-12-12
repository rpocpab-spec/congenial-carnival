using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Windows;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace MacExplorer
{
    /// <summary>Встроенные значки и шрифт; папки Icons и Fonts рядом с программой могут их заменить.</summary>
    static class Assets
    {
        static readonly Dictionary<string, ImageSource> cache = new Dictionary<string, ImageSource>(StringComparer.OrdinalIgnoreCase);
        public static string Root = AppDomain.CurrentDomain.BaseDirectory;
        public static string IconDir => Path.Combine(Root, "Icons");
        public static string FontDir => Path.Combine(Root, "Fonts");
        public static FontFamily Font = new FontFamily("Segoe UI");

        public static void Init()
        {
            LoadFont();
        }

        static void LoadFont()
        {
            // встроенный SF; файл в папке Fonts рядом с программой имеет приоритет
            Font = new FontFamily(new Uri("pack://application:,,,/"), "./Embedded/#System Font");
            if (!Directory.Exists(FontDir)) return;
            var files = Directory.GetFiles(FontDir)
                .Where(f => f.EndsWith(".ttf", StringComparison.OrdinalIgnoreCase) || f.EndsWith(".otf", StringComparison.OrdinalIgnoreCase))
                .OrderBy(f => Rank(Path.GetFileName(f))).ToList();
            foreach (var f in files)
            {
                try
                {
                    var fam = Fonts.GetFontFamilies(new Uri(f)).FirstOrDefault();
                    if (fam != null) { Font = fam; return; }
                }
                catch { }
            }
        }

        static int Rank(string n)
        {
            string[] order = { "SFNS.ttf", "SFNSText.ttf", "SF-Pro-Text-Regular.otf", "SF-Pro.ttf" };
            int i = Array.FindIndex(order, o => o.Equals(n, StringComparison.OrdinalIgnoreCase));
            return i < 0 ? order.Length : i;
        }

        /// <summary>Значок по имени из Catalina: из папки Icons, иначе встроенный; null, если нет нигде.</summary>
        public static ImageSource Find(string name) => FindFile(name) ?? Embedded(name);

        public static ImageSource FindFile(string name)
        {
            if (cache.TryGetValue(name, out var img)) return img;
            foreach (var ext in new[] { ".png", ".icns", ".ico" })
            {
                var p = Path.Combine(IconDir, name + ext);
                if (!File.Exists(p)) continue;
                try
                {
                    var data = File.ReadAllBytes(p);
                    if (ext == ".icns") data = LargestPng(data);
                    if (data != null) img = Decode(data);
                }
                catch { }
                if (img != null) break;
            }
            cache[name] = img;
            return img;
        }

        /// <summary>Значок, встроенный в программу.</summary>
        public static ImageSource Embedded(string name)
        {
            if (cache.TryGetValue("@" + name, out var img)) return img;
            using var stream = typeof(Assets).Assembly.GetManifestResourceStream(name + ".png");
            if (stream == null) return null;
            var copy = new MemoryStream();
            stream.CopyTo(copy);
            return cache["@" + name] = Decode(copy.ToArray());
        }

        public static ImageSource Icon(string name, string fallback)
        {
            return Find(name) ?? Fallback(fallback);
        }

        static ImageSource Decode(byte[] data)
        {
            var d = BitmapDecoder.Create(new MemoryStream(data), BitmapCreateOptions.None, BitmapCacheOption.OnLoad);
            var frame = d.Frames.OrderByDescending(f => f.PixelWidth).First();
            frame.Freeze();
            return frame;
        }

        static byte[] LargestPng(byte[] d)
        {
            byte[] best = null;
            int p = 8;
            while (p + 8 <= d.Length)
            {
                int len = (d[p + 4] << 24) | (d[p + 5] << 16) | (d[p + 6] << 8) | d[p + 7];
                if (len < 8 || p + len > d.Length) break;
                if (len > 16 && d[p + 8] == 0x89 && d[p + 9] == 'P' && (best == null || len - 8 > best.Length))
                {
                    best = new byte[len - 8];
                    Array.Copy(d, p + 8, best, 0, len - 8);
                }
                p += len;
            }
            return best;
        }

        // Простые собственные заглушки, пока в папке Icons нет файла.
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
