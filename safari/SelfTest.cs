using System;
using System.Drawing.Imaging;
using System.IO;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Media;

namespace MacSafari
{
    static class SelfTest
    {
        public static int Run(Application app, string outDir)
        {
            Directory.CreateDirectory(outDir);
            var log = Path.Combine(outDir, "log.txt");
            File.WriteAllText(log, "");
            int failed = 0;
            void Check(string name, bool ok, string detail = "")
            {
                if (!ok) failed++;
                File.AppendAllText(log, (ok ? "ok   " : "FAIL ") + name + " " + detail + "\r\n");
            }
            void Say(string m) => File.AppendAllText(log, m + "\r\n");
            AppDomain.CurrentDomain.UnhandledException += (s, e) => Say("crash " + e.ExceptionObject);
            app.DispatcherUnhandledException += (s, e) => { Check("unhandled", false, e.Exception.ToString()); e.Handled = true; };

            var temp = Path.Combine(Path.GetTempPath(), "macsafari-test");
            if (Directory.Exists(temp)) Directory.Delete(temp, true);
            Directory.CreateDirectory(temp);
            Store.Root = temp;
            BrowserWindow.Silent = true;
            BrowserWindow.ProfileDir = Path.Combine(temp, "profile");
            string Page(string name, string title, string color, string extra = "")
            {
                var f = Path.Combine(temp, name + ".html");
                File.WriteAllText(f, $"<!doctype html><meta charset=utf-8><title>{title}</title><body style='margin:0;font:28px system-ui;background:{color}'><div style='padding:40px'>{title}{extra}</div>");
                return new Uri(f).AbsoluteUri;
            }

            Say("start");
            BrowserWindow w;
            try { w = new BrowserWindow(false, Page("one", "Первая страница", "#eef4ff", "<p><a id=n target=_blank href='two.html'>ссылка в новой вкладке</a>")); }
            catch (Exception ex) { Say("FAIL window " + ex); return 1; }
            Say("window created");
            w.Left = 0; w.Top = 0; w.Width = 1000; w.Height = 640; w.WindowStartupLocation = WindowStartupLocation.Manual; w.Topmost = true;

            async Task Wait(Func<bool> until, int seconds = 20)
            {
                for (int i = 0; i < seconds * 10 && !until(); i++) await Task.Delay(100);
                await Task.Delay(700);
            }
            void Shot(string name)
            {
                var m = PresentationSource.FromVisual(w).CompositionTarget.TransformToDevice;
                var p = w.PointToScreen(new Point(0, 0));
                using (var bmp = new System.Drawing.Bitmap((int)(w.ActualWidth * m.M11), (int)(w.ActualHeight * m.M22)))
                {
                    using (var g = System.Drawing.Graphics.FromImage(bmp)) g.CopyFromScreen((int)p.X, (int)p.Y, 0, 0, bmp.Size);
                    bmp.Save(Path.Combine(outDir, name + ".png"), ImageFormat.Png);
                }
            }

            w.Loaded += async (s, e) =>
            {
                try
                {
                    Say("loaded");
                    var first = w.current;
                    await Wait(() => first.Title == "Первая страница" && !first.Loading);
                    Check("page loads", first.Title == "Первая страница", first.Title);
                    w.Activate();
                    Shot("1-one-tab");

                    await first.Core.ExecuteScriptAsync("document.getElementById('n').click()");
                    await Wait(() => w.tabs.Count == 2 && w.current.Title == "Вторая");
                    Check("link opens a tab", w.tabs.Count == 2 && w.current != first, w.tabs.Count.ToString());
                    var third = w.NewTab(Page("three", "Третья страница", "#fff3e6"), true);
                    await Wait(() => third.Title == "Третья страница" && !third.Loading);
                    Shot("2-three-tabs");

                    var child = w.tabs[1];
                    w.Select(child);
                    w.CloseTab(child);
                    Check("closing returns to the tab it came from", w.current == first);

                    w.Select(third);
                    w.TogglePin(third);
                    Check("pinned tab moves to the front", w.tabs[0] == third);
                    w.CloseKey();
                    Check("Ctrl+W keeps a pinned tab", w.tabs.Contains(third) && w.current == first);
                    await Wait(() => false, 1);
                    Shot("3-pinned");

                    w.NewTab(null, true);
                    await Wait(() => false, 1);
                    Check("new tab shows the start page", w.current.StartPage && w.startPage.Visibility == Visibility.Visible);
                    Shot("4-start-page");

                    w.FocusAddress();
                    w.address.Text = "стран";
                    await Wait(() => false, 1);
                    Check("suggestions from history", w.suggestions.IsOpen);
                    Shot("5-suggestions");
                    w.suggestions.IsOpen = false;

                    Check("address becomes url", BrowserWindow.Resolve("apple.com") == "https://apple.com");
                    Check("words become a search", BrowserWindow.Resolve("привет мир").StartsWith("https://www.google.com/search?q="));

                    w.Select(first);
                    await Wait(() => false, 1);
                    w.ToggleOverview();
                    await Wait(() => false, 2);
                    Shot("6-overview");
                    w.ToggleOverview();
                    w.ShowSidebar(true);
                    await Wait(() => false, 1);
                    Shot("7-history");

                    Check("iCloud extension loads", ICloud.Status == "подключено", ICloud.Status + " " + ICloud.PopupUrl);

                    ICloud.Forget();
                    await ICloud.Load(first.Core.Profile);
                    Check("iCloud extension loads a second time", ICloud.Status == "подключено", ICloud.Status);

                    var priv = new BrowserWindow(true, Page("private", "Частная", "#eee"));
                    priv.Show();
                    await Wait(() => priv.current.Title == "Частная");
                    Check("private window loads", priv.current.Title == "Частная", priv.current.Title);
                    Check("private page stays out of history", !Store.Data.History.Any(h => h.Title == "Частная"));
                    priv.Close();
                }
                catch (Exception ex) { Check("exception", false, ex.ToString()); }
                File.AppendAllText(log, "failed=" + failed + "\r\n");
                w.Close();
            };
            Page("two", "Вторая", "#eaffea");
            app.ShutdownMode = ShutdownMode.OnMainWindowClose;
            app.Run(w);
            return failed;
        }
    }
}
