using System;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.IO;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text;
using System.Text.RegularExpressions;
using System.Threading;
using Microsoft.Win32;

/// Держит в библиотеке приложений MyDockFinder значок календаря с сегодняшней датой.
/// Лежит в папке MyDockFinder\CatalinaCalendar. Окон нет.
/// Обычный запуск: включить автозапуск и следить за датой. --off: выключить. --once: нарисовать и выйти.
static class Program
{
    const string Run = @"Software\Microsoft\Windows\CurrentVersion\Run", Value = "CatalinaCalendarIcon";
    const string StopName = "CatalinaCalendarIcon.Stop", OneName = "CatalinaCalendarIcon.One";

    static int Main(string[] args)
    {
        var mode = args.Length > 0 ? args[0] : "";
        var self = Assembly.GetExecutingAssembly().Location;
        var root = Path.GetDirectoryName(Path.GetDirectoryName(self));
        if (mode == "--off")
        {
            using (var k = Registry.CurrentUser.OpenSubKey(Run, true)) k?.DeleteValue(Value, false);
            if (EventWaitHandle.TryOpenExisting(StopName, out var running)) running.Set();
            return 0;
        }
        if (mode == "--once") return Try(root) ? 0 : 1;

        using (var k = Registry.CurrentUser.CreateSubKey(Run)) k.SetValue(Value, "\"" + self + "\"");
        var one = new Mutex(true, OneName, out bool first);
        var stop = new EventWaitHandle(false, EventResetMode.ManualReset, StopName);
        if (!first)
        {
            // сменяем работающую копию (в том числе прежнюю версию из другого файла)
            stop.Set();
            try { if (!one.WaitOne(10000)) return 1; }
            catch (AbandonedMutexException) { }
        }
        stop.Reset();
        do Try(root);
        while (!stop.WaitOne(TimeSpan.FromSeconds(30)));
        GC.KeepAlive(one);
        return 0;
    }

    static bool Try(string root)
    {
        try { Draw(root, DateTime.Now.AddSeconds(60)); return true; }   // Catalina берёт время на минуту вперёд
        catch (Exception e)
        {
            try { File.WriteAllText(Path.Combine(root, "CatalinaCalendar", "CalendarIcon.log"), DateTime.Now + " " + e); } catch { }
            return false;
        }
    }

    static Bitmap Layer(string name)
    {
        using (var s = Assembly.GetExecutingAssembly().GetManifestResourceStream(name + ".png")) return new Bitmap(s);
    }

    static void Draw(string root, DateTime day)
    {
        // имя картинки: название ярлыка и контрольная сумма его полного пути, как он записан в списке библиотеки
        var list = File.ReadAllText(Path.Combine(root, "padconfig.xml"));
        var found = Regex.Match(list, "path=\"([^\"]*\\\\Календарь\\.lnk)\"");
        if (!found.Success) return;   // значок убрали из библиотеки
        var key = "Календарь_" + Crc(Encoding.Unicode.GetBytes(found.Groups[1].Value)).ToString("x");
        var target = Path.Combine(root, "launchpad", "png", key + ".png");

        var bytes = new MemoryStream();
        using (var icon = new Bitmap(256, 256, PixelFormat.Format32bppArgb))
        {
            using (var g = Graphics.FromImage(icon))
                foreach (var name in new[] { "base", "m" + day.Month, "d" + day.Day })
                    using (var layer = Layer(name)) g.DrawImage(layer, new Rectangle(0, 0, 256, 256));
            icon.Save(bytes, ImageFormat.Png);
        }
        var data = bytes.ToArray();
        Write(target, data);
        // MyDockFinder показывает свою уменьшенную копию: квадрат из точек BGRA с учётом прозрачности
        var copy = Path.Combine(root, "cache.gpuico", key);
        if (!File.Exists(copy)) return;
        long length = new FileInfo(copy).Length;
        int size = (int)Math.Round(Math.Sqrt(length / 4.0));
        if (size < 16 || size > 1024 || 4L * size * size != length) return;
        Write(copy, Raw(data, size));
    }

    static void Write(string path, byte[] data)
    {
        if (File.Exists(path) && Same(File.ReadAllBytes(path), data)) return;
        Directory.CreateDirectory(Path.GetDirectoryName(path));
        File.WriteAllBytes(path, data);
    }

    static byte[] Raw(byte[] png, int size)
    {
        using (var source = new Bitmap(new MemoryStream(png)))
        using (var small = new Bitmap(size, size, PixelFormat.Format32bppPArgb))
        {
            using (var g = Graphics.FromImage(small))
            using (var edges = new ImageAttributes())
            {
                g.InterpolationMode = InterpolationMode.HighQualityBicubic;
                g.PixelOffsetMode = PixelOffsetMode.HighQuality;
                edges.SetWrapMode(WrapMode.TileFlipXY);
                g.DrawImage(source, new Rectangle(0, 0, size, size), 0, 0, source.Width, source.Height, GraphicsUnit.Pixel, edges);
            }
            var bits = small.LockBits(new Rectangle(0, 0, size, size), ImageLockMode.ReadOnly, PixelFormat.Format32bppPArgb);
            var raw = new byte[4 * size * size];
            for (int y = 0; y < size; y++) Marshal.Copy(bits.Scan0 + y * bits.Stride, raw, y * size * 4, size * 4);
            small.UnlockBits(bits);
            return raw;
        }
    }

    static bool Same(byte[] a, byte[] b)
    {
        if (a.Length != b.Length) return false;
        for (int i = 0; i < a.Length; i++) if (a[i] != b[i]) return false;
        return true;
    }

    static uint Crc(byte[] data)
    {
        uint c = 0xFFFFFFFF;
        foreach (var x in data)
        {
            c ^= x;
            for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320 & (uint)-(int)(c & 1));
        }
        return ~c;
    }
}
