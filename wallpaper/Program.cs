// Catalina's dynamic desktop on Windows: the island pictures and the sun positions
// they belong to come from Catalina.heic; the picture that fits the real sun is shown.
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Threading;
using System.Windows.Forms;
using System.Xml.Linq;
using Microsoft.Win32;

static class Program
{
    const string Name = "CatalinaWallpaper";
    const string RunKey = @"Software\Microsoft\Windows\CurrentVersion\Run";

    class Frame { public int Index; public double Alt, Az; }
    static List<Frame> frames = new List<Frame>();
    static int light, dark;
    static readonly string Data = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), Name);
    static string applied = "";
    static string mode = "dynamic";          // dynamic | light | dark
    static double lat, lon;

    [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern bool SystemParametersInfo(int action, int p, string s, int flags);
    [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern IntPtr FindWindow(string cls, string title);
    [DllImport("user32.dll")] static extern IntPtr SendMessageTimeout(IntPtr h, int msg, IntPtr w, IntPtr l, int flags, int ms, out IntPtr result);
    [DllImport("user32.dll")] static extern bool SetProcessDPIAware();

    static Stream Res(string name) => Assembly.GetExecutingAssembly().GetManifestResourceStream(name);

    // <dict> of the apple_desktop:solar property list
    static object Plist(XElement e)
    {
        if (e.Name == "dict")
        {
            var d = new Dictionary<string, object>();
            var c = e.Elements().ToList();
            for (int i = 0; i + 1 < c.Count; i += 2) d[c[i].Value] = Plist(c[i + 1]);
            return d;
        }
        if (e.Name == "array") return e.Elements().Select(Plist).ToList();
        return double.Parse(e.Value, CultureInfo.InvariantCulture);
    }

    static void LoadSchedule()
    {
        using var s = Res("solar.plist");
        var doc = XDocument.Load(System.Xml.XmlReader.Create(s, new System.Xml.XmlReaderSettings { DtdProcessing = System.Xml.DtdProcessing.Ignore }));
        var root = (Dictionary<string, object>)Plist(doc.Root.Elements().First());
        foreach (Dictionary<string, object> f in (List<object>)root["si"])
            frames.Add(new Frame { Index = (int)(double)f["i"], Alt = (double)f["a"], Az = (double)f["z"] });
        var ap = (Dictionary<string, object>)root["ap"];
        light = (int)(double)ap["l"];
        dark = (int)(double)ap["d"];
    }

    // NOAA solar position: altitude and azimuth (clockwise from north), degrees
    static void Sun(DateTime utc, double latitude, double longitude, out double alt, out double az)
    {
        double rad = Math.PI / 180;
        double n = (utc - new DateTime(2000, 1, 1, 12, 0, 0, DateTimeKind.Utc)).TotalDays;
        double T = n / 36525;
        double L = (280.46646 + T * (36000.76983 + T * 0.0003032)) % 360;
        double M = 357.52911 + T * (35999.05029 - 0.0001537 * T);
        double C = Math.Sin(M * rad) * (1.914602 - T * 0.004817) + Math.Sin(2 * M * rad) * 0.019993 + Math.Sin(3 * M * rad) * 0.000289;
        double omega = 125.04 - 1934.136 * T;
        double lambda = L + C - 0.00569 - 0.00478 * Math.Sin(omega * rad);
        double eps = 23.439291 - 0.0130042 * T + 0.00256 * Math.Cos(omega * rad);
        double dec = Math.Asin(Math.Sin(eps * rad) * Math.Sin(lambda * rad));
        double ra = Math.Atan2(Math.Cos(eps * rad) * Math.Sin(lambda * rad), Math.Cos(lambda * rad));
        double gmst = (280.46061837 + 360.98564736629 * n) % 360;
        double H = (gmst + longitude) * rad - ra;
        double phi = latitude * rad;
        alt = Math.Asin(Math.Sin(phi) * Math.Sin(dec) + Math.Cos(phi) * Math.Cos(dec) * Math.Cos(H)) / rad;
        az = (Math.Atan2(Math.Sin(H), Math.Cos(H) * Math.Sin(phi) - Math.Tan(dec) * Math.Cos(phi)) / rad + 180 + 360) % 360;
    }

    static int Pick(DateTime utc)
    {
        if (mode == "light") return light;
        if (mode == "dark") return dark;
        Sun(utc, lat, lon, out var alt, out var az);
        // Morning pictures before the sun crosses the south, evening ones after it;
        // among those, the one taken at the closest sun height.
        bool morning = az < 180;
        return frames.Where(f => (f.Az < 180) == morning).OrderBy(f => Math.Abs(f.Alt - alt)).First().Index;
    }

    // centre-crop to the screen shape, like "Fill Screen" on the Mac
    static void Render(int index, Size size, string path)
    {
        using var s = Res(index + ".jpg");
        using var src = Image.FromStream(s);
        using var bmp = new Bitmap(size.Width, size.Height, PixelFormat.Format24bppRgb);
        using (var g = Graphics.FromImage(bmp))
        using (var attr = new ImageAttributes())
        {
            g.InterpolationMode = InterpolationMode.HighQualityBicubic;
            g.PixelOffsetMode = PixelOffsetMode.HighQuality;
            attr.SetWrapMode(WrapMode.TileFlipXY);
            double k = Math.Max((double)size.Width / src.Width, (double)size.Height / src.Height);
            int w = (int)Math.Round(size.Width / k), h = (int)Math.Round(size.Height / k);
            g.DrawImage(src, new Rectangle(Point.Empty, size), (src.Width - w) / 2, (src.Height - h) / 2, w, h, GraphicsUnit.Pixel, attr);
        }
        bmp.Save(path, ImageFormat.Png);
    }

    static void Apply(bool force = false)
    {
        try
        {
            var size = Screen.PrimaryScreen.Bounds.Size;
            int index = Pick(DateTime.UtcNow);
            string key = index + "_" + size.Width + "x" + size.Height;
            if (!force && key == applied) return;
            string path = Path.Combine(Data, "catalina_" + key + ".png");
            if (!File.Exists(path)) Render(index, size, path);
            using (var desk = Registry.CurrentUser.OpenSubKey(@"Control Panel\Desktop", true))
            {
                desk.SetValue("WallpaperStyle", "10");
                desk.SetValue("TileWallpaper", "0");
            }
            // with the worker window in place Explorer cross-fades instead of jumping
            SendMessageTimeout(FindWindow("Progman", null), 0x052C, IntPtr.Zero, IntPtr.Zero, 0, 1000, out _);
            if (SystemParametersInfo(20, 0, path, 3)) applied = key;
            Log("frame " + index + " at " + size.Width + "x" + size.Height + " ok=" + (applied == key));
        }
        catch (Exception e) { Log(e.Message); }
    }

    static void Log(string text)
    {
        try
        {
            string p = Path.Combine(Data, "log.txt");
            if (File.Exists(p) && new FileInfo(p).Length > 100000) File.Delete(p);
            File.AppendAllText(p, DateTime.Now.ToString("yyyy-MM-dd HH:mm:ss ") + text + "\r\n");
        }
        catch { }
    }

    // settings.txt: "mode=dynamic", "lat=55.75", "lon=37.62"
    static void LoadSettings()
    {
        // without Location Services the Mac uses the time zone's city
        var zone = TimeZoneInfo.Local;
        if (zone.BaseUtcOffset == TimeSpan.FromHours(3)) { lat = 55.75; lon = 37.62; }
        else { lat = 50; lon = zone.BaseUtcOffset.TotalHours * 15; }
        string p = Path.Combine(Data, "settings.txt");
        if (!File.Exists(p)) { SaveSettings(); return; }
        foreach (var line in File.ReadAllLines(p))
        {
            var kv = line.Split(new[] { '=' }, 2);
            if (kv.Length != 2) continue;
            var v = kv[1].Trim().Replace(',', '.');
            if (kv[0].Trim() == "mode") mode = v;
            if (kv[0].Trim() == "lat" && double.TryParse(v, NumberStyles.Float, CultureInfo.InvariantCulture, out var a)) lat = a;
            if (kv[0].Trim() == "lon" && double.TryParse(v, NumberStyles.Float, CultureInfo.InvariantCulture, out var o)) lon = o;
        }
    }

    static void SaveSettings() => File.WriteAllText(Path.Combine(Data, "settings.txt"),
        string.Format(CultureInfo.InvariantCulture, "mode={0}\r\nlat={1}\r\nlon={2}\r\n", mode, lat, lon));

    static void Autostart(bool on)
    {
        using var k = Registry.CurrentUser.CreateSubKey(RunKey);
        if (on) k.SetValue(Name, "\"" + Application.ExecutablePath + "\"");
        else k.DeleteValue(Name, false);
    }

    [STAThread]
    static int Main(string[] args)
    {
        SetProcessDPIAware();
        Directory.CreateDirectory(Data);
        LoadSchedule();
        LoadSettings();

        // --day yyyy-MM-dd out.txt : which picture is shown through a day (for checks)
        if (args.Length == 3 && args[0] == "--day")
        {
            var day = DateTime.ParseExact(args[1], "yyyy-MM-dd", CultureInfo.InvariantCulture);
            var sb = new System.Text.StringBuilder();
            int last = -1;
            for (int m = 0; m < 1440; m++)
            {
                var utc = TimeZoneInfo.ConvertTimeToUtc(day.AddMinutes(m));
                int i = Pick(utc);
                if (i == last) continue;
                Sun(utc, lat, lon, out var alt, out var az);
                sb.AppendFormat(CultureInfo.InvariantCulture, "{0:hh\\:mm} frame {1} sun alt {2:0.0} az {3:0.0}\r\n", TimeSpan.FromMinutes(m), i, alt, az);
                last = i;
            }
            File.WriteAllText(args[2], sb.ToString());
            return 0;
        }

        using var stop = new EventWaitHandle(false, EventResetMode.ManualReset, Name + "Stop");
        bool off = args.Contains("--off");
        // replace a running older copy
        foreach (var p in Process.GetProcessesByName(Process.GetCurrentProcess().ProcessName))
            if (p.Id != Process.GetCurrentProcess().Id && p.SessionId == Process.GetCurrentProcess().SessionId)
            {
                stop.Set();
                if (!p.WaitForExit(5000)) p.Kill();
            }
        stop.Reset();
        if (off) { Autostart(false); return 0; }

        applied = "";
        if (args.Contains("--once")) { Apply(true); return applied == "" ? 1 : 0; }
        Autostart(true);
        Apply(true);

        var menu = new ContextMenuStrip();
        var items = new[] { ("dynamic", "Динамически"), ("light", "Светлый (неподвижный)"), ("dark", "Тёмный (неподвижный)") };
        foreach (var (id, title) in items)
        {
            var item = new ToolStripMenuItem(title) { Tag = id, Checked = mode == id };
            item.Click += (o, e) =>
            {
                mode = id;
                foreach (var i in menu.Items.OfType<ToolStripMenuItem>()) i.Checked = (i.Tag as string) == id;
                SaveSettings(); Apply();
            };
            menu.Items.Add(item);
        }
        menu.Items.Add(new ToolStripSeparator());
        menu.Items.Add("Координаты…", null, (o, e) => Process.Start("notepad.exe", "\"" + Path.Combine(Data, "settings.txt") + "\""));
        menu.Items.Add("Выключить и убрать из автозагрузки", null, (o, e) => { Autostart(false); Application.Exit(); });
        using var tray = new NotifyIcon { Text = "Обои Catalina", Icon = Icon.ExtractAssociatedIcon(Application.ExecutablePath), ContextMenuStrip = menu, Visible = true };

        var timer = new System.Windows.Forms.Timer { Interval = 1000 };
        int tick = 0;
        timer.Tick += (o, e) =>
        {
            if (stop.WaitOne(0)) { Application.Exit(); return; }
            if (++tick % 30 == 0) { LoadSettings(); Apply(); }
        };
        timer.Start();
        SystemEvents.DisplaySettingsChanged += (o, e) => Apply();
        SystemEvents.PowerModeChanged += (o, e) => { if (e.Mode == PowerModes.Resume) Apply(true); };
        Application.Run();
        tray.Visible = false;
        return 0;
    }
}
