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
        public static ImageBrush Behind(int x, int y, int width, int height)
        {
            try
            {
                using var screen = new System.Drawing.Bitmap(width, height);
                using (var g = System.Drawing.Graphics.FromImage(screen)) g.CopyFromScreen(x, y, 0, 0, screen.Size);
                // сильное размытие: уменьшить в 16 раз и растянуть обратно, в два приёма — без квадратов
                using var small = Scaled(screen, Math.Max(2, width / 16), Math.Max(2, height / 16));
                using var smooth = Scaled(small, Math.Max(2, width / 4), Math.Max(2, height / 4));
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
