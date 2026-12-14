using System;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Interop;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace MacExplorer
{
    /// <summary>
    /// Размытый снимок того, что под меню или панелью, — фон под светлой заливкой, как «вибрация» macOS.
    /// Системное размытие Windows под прозрачными окнами то есть, то нет (и даёт серый), а снимок работает всегда.
    /// </summary>
    static class Vibrancy
    {
        [DllImport("gdi32.dll")] static extern bool DeleteObject(IntPtr handle);

        /// <param name="x">прямоугольник экрана в пикселях; окно на нём ещё не должно быть показано</param>
        /// <param name="material">смешать по рецепту материала MacLight из прошивки (SystemAppearance, «Mica: MacLight»)</param>
        public static ImageBrush Behind(int x, int y, int width, int height, bool material = false)
        {
            try
            {
                using var screen = new System.Drawing.Bitmap(width, height);
                using (var g = System.Drawing.Graphics.FromImage(screen)) g.CopyFromScreen(x, y, 0, 0, screen.Size);
                // сильное размытие: уменьшить в 16 раз и растянуть обратно, в два приёма — без квадратов
                using var small = Scaled(screen, Math.Max(2, width / 16), Math.Max(2, height / 16));
                using var smooth = Scaled(small, Math.Max(2, width / 4), Math.Max(2, height / 4));
                if (material) MacLight(smooth);
                var h = smooth.GetHbitmap();
                try
                {
                    var picture = Imaging.CreateBitmapSourceFromHBitmap(h, IntPtr.Zero, Int32Rect.Empty, BitmapSizeOptions.FromEmptyOptions());
                    picture.Freeze();
                    return new ImageBrush(picture) { Stretch = Stretch.Fill };
                }
                finally { DeleteObject(h); }
            }
            catch (Exception) { return null; }   // экран снять нельзя — останется одна заливка
        }

        // насыщенность 1,8 → сверху #F7F7F7 на 70 % → не светлее #F0F0F0 (слой Tint, darken)
        static void MacLight(System.Drawing.Bitmap picture)
        {
            var area = new System.Drawing.Rectangle(0, 0, picture.Width, picture.Height);
            var data = picture.LockBits(area, System.Drawing.Imaging.ImageLockMode.ReadWrite, System.Drawing.Imaging.PixelFormat.Format32bppArgb);
            var bytes = new byte[data.Stride * picture.Height];
            Marshal.Copy(data.Scan0, bytes, 0, bytes.Length);
            for (int i = 0; i < bytes.Length; i += 4)
            {
                double light = 0.0722 * bytes[i] + 0.7152 * bytes[i + 1] + 0.2126 * bytes[i + 2];
                for (int c = 0; c < 3; c++)
                {
                    var v = Math.Max(0, Math.Min(255, light + 1.8 * (bytes[i + c] - light)));
                    bytes[i + c] = (byte)Math.Min(240, v * 0.3 + 247 * 0.7);
                }
                bytes[i + 3] = 255;
            }
            Marshal.Copy(bytes, 0, data.Scan0, bytes.Length);
            picture.UnlockBits(data);
        }

        static System.Drawing.Bitmap Scaled(System.Drawing.Bitmap source, int width, int height)
        {
            var result = new System.Drawing.Bitmap(width, height);
            using var g = System.Drawing.Graphics.FromImage(result);
            g.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.HighQualityBilinear;
            using var edges = new System.Drawing.Imaging.ImageAttributes();
            edges.SetWrapMode(System.Drawing.Drawing2D.WrapMode.TileFlipXY);   // без тёмной каймы по краям
            g.DrawImage(source, new System.Drawing.Rectangle(0, 0, width, height), 0, 0, source.Width, source.Height, System.Drawing.GraphicsUnit.Pixel, edges);
            return result;
        }
    }
}
