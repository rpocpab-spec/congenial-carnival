using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.IO;
using System.Reflection;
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
        if (!first) { Try(root); return 0; }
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
        var target = Path.Combine(root, "launchpad", "png", "Календарь_" + Crc(Encoding.Unicode.GetBytes(found.Groups[1].Value)).ToString("x") + ".png");

        var bytes = new MemoryStream();
        using (var icon = new Bitmap(256, 256, PixelFormat.Format32bppArgb))
        {
            using (var g = Graphics.FromImage(icon))
                foreach (var name in new[] { "base", "m" + day.Month, "d" + day.Day })
                    using (var layer = Layer(name)) g.DrawImage(layer, new Rectangle(0, 0, 256, 256));
            icon.Save(bytes, ImageFormat.Png);
        }
        var data = bytes.ToArray();
        if (File.Exists(target) && Same(File.ReadAllBytes(target), data)) return;
        Directory.CreateDirectory(Path.GetDirectoryName(target));
        File.WriteAllBytes(target, data);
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
