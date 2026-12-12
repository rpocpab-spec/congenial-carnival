using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.IO;
using System.Windows;
using System.Windows.Threading;

namespace MacSafari
{
    /// <summary>First check: does the WebKit view live inside our WPF window and draw a page?</summary>
    static class Spike
    {
        [STAThread]
        static int Main(string[] args)
        {
            var outDir = args.Length > 1 ? args[1] : "ci-safari";
            Directory.CreateDirectory(outDir);
            var log = Path.Combine(outDir, "log.txt");
            File.WriteAllText(log, "");
            Action<string> say = m => File.AppendAllText(log, m + "\r\n");
            AppDomain.CurrentDomain.UnhandledException += (s, e) => say("crash " + e.ExceptionObject);
            try
            {
                WK.Init(args[0]);
                say("engine ok");
                var app = new Application();
                var host = new WebKitHost();
                var w = new Window { Title = "spike", Width = 900, Height = 600, Left = 0, Top = 0, Content = host, Topmost = true };
                var page = Path.GetFullPath(Path.Combine(outDir, "page.html"));
                File.WriteAllText(page, "<!doctype html><meta charset=utf-8><title>local ok</title><body style='font:40px sans-serif;background:#cde'>Привет из WebKit<p id=u></p><script>u.textContent=navigator.userAgent</script>");
                var urls = new[] { new Uri(page).AbsoluteUri, "https://example.com/", "https://www.wikipedia.org/" };
                int i = 0, ticks = 0, failed = 0;
                w.Loaded += (s, e) =>
                {
                    host.Navigate(urls[0]);
                    var t = new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(250) };
                    t.Tick += (a, b) =>
                    {
                        ticks++;
                        bool done = ticks > 8 && host.Progress >= 1 && host.Title.Length > 0;
                        if (!done && ticks < 120) return;
                        if (ticks < 12) return;
                        say($"{(done ? "ok  " : "FAIL")} {urls[i]} -> title='{host.Title}' url='{host.Address}' progress={host.Progress}");
                        if (!done) failed++;
                        using (var bmp = new Bitmap(900, 600))
                        {
                            using (var g = Graphics.FromImage(bmp)) g.CopyFromScreen(0, 0, 0, 0, bmp.Size);
                            bmp.Save(Path.Combine(outDir, $"page{i}.png"), ImageFormat.Png);
                        }
                        ticks = 0;
                        if (++i < urls.Length) host.Navigate(urls[i]);
                        else { t.Stop(); say("failed=" + failed); w.Close(); }
                    };
                    t.Start();
                };
                app.Run(w);
                return failed;
            }
            catch (Exception e) { say("error " + e); return 1; }
        }
    }
}
