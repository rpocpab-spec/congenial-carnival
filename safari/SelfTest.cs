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
        struct Area { public int Left, Top, Right, Bottom; }
        [System.Runtime.InteropServices.DllImport("user32.dll", EntryPoint = "mouse_event")] static extern void Click(int flags, int x, int y, int data, IntPtr extra);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr hwnd, out Area r);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern IntPtr SendMessage(IntPtr hwnd, int msg, IntPtr w, IntPtr l);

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
            void Shot(string name, Window shot = null)
            {
                var w_ = shot ?? w;
                var m = PresentationSource.FromVisual(w).CompositionTarget.TransformToDevice;
                var p = w_.PointToScreen(new Point(0, 0));
                if (shot != null) shot.Topmost = true;
                using (var bmp = new System.Drawing.Bitmap((int)(w_.ActualWidth * m.M11), (int)(w_.ActualHeight * m.M22)))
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
                    var tiles = ((System.Windows.Controls.Canvas)w.overview.Content).Children.Count;
                    Check("overview: a tile per tab and the «+» tile", tiles == w.tabs.Count + 1, tiles + " for " + w.tabs.Count);
                    // размеры по формулам Safari: одна плитка — поля 0,2 ширины + 30; четыре и больше — 20 и 50
                    var solo = BrowserWindow.TileRect(0, 1, 1000, 0.5);
                    var five = BrowserWindow.TileRect(4, 5, 1000, 0.5);
                    Check("overview tile sizes follow Safari", solo.X == 230 && solo.Width == 540 && solo.Height == 295 && five.X == 50 && five.Width == 210 && five.Y == 25 + 130 + 45, solo + " / " + five);
                    // крестик в обзоре: плитка исчезает, обзор не строится заново с «влётом»
                    var extra = w.NewTab(null, false);
                    await Task.Delay(300);
                    if (w.overview.Visibility == Visibility.Visible) { w.ToggleOverview(); await Task.Delay(700); }
                    w.ToggleOverview();
                    await Task.Delay(900);
                    var stayed = w.current;
                    w.CloseTab(extra);
                    await Task.Delay(50);
                    var rest = (System.Windows.Controls.Canvas)w.overview.Content;
                    var still = true;
                    foreach (FrameworkElement part in rest.Children) still &= part.RenderTransform.Value.IsIdentity && part.Opacity == 1;
                    Check("closing a tile keeps the overview still", still && w.overview.Visibility == Visibility.Visible && rest.Children.Count == w.tabs.Count + 1 && w.current == stayed, rest.Children.Count + " for " + w.tabs.Count);
                    w.ToggleOverview();
                    w.ShowSidebar(true);
                    await Wait(() => false, 1);
                    Shot("7-history");

                    w.ToggleSidebar();
                    await Wait(() => false, 1);
                    w.Activate();
                    w.NewTab(Page("art", "Статья", "#fff", "<article>" + string.Concat(Enumerable.Repeat("<p>Это обычный абзац статьи, в нём достаточно слов, чтобы режим чтения посчитал страницу статьёй и показал только текст.</p>", 14)) + "</article>"), true);
                    var article = w.current;
                    await Wait(() => article.ReaderAvailable);
                    Check("reader offered for an article", article.ReaderAvailable);
                    Check("favicon or title in tab", article.Title == "Статья", article.Title);
                    Shot("8-article");
                    w.ToggleReader();
                    await Wait(() => article.ReaderOn, 5);
                    Check("reader opens", article.ReaderOn);
                    Shot("9-reader");
                    w.ToggleReader();
                    await Wait(() => !article.ReaderOn, 5);
                    w.ShowFind();
                    await Wait(() => false, 1);
                    Shot("10-find");
                    w.HideFind();
                    var before = w.tabs.Count;
                    for (int i = 0; i < 9; i++) w.NewTab(Page("t" + i, "Вкладка " + i, "#fff"), true);
                    await Wait(() => false, 3);
                    var strip = w.tabStrip;
                    Check("tabs keep the minimum width", strip.Place(w.current).Width >= 119.5, strip.Place(w.current).Width.ToString());
                    Check("current tab stays visible", strip.Place(w.current).Left >= -0.5 && strip.Place(w.current).Right <= strip.ActualWidth + 0.5, strip.Place(w.current).ToString() + " " + strip.ActualWidth);
                    Shot("11-many-tabs");
                    while (w.tabs.Count > before) w.CloseTab(w.tabs[w.tabs.Count - 1]);
                    var share = w.current;
                    w.ShowDownloads();
                    await Wait(() => false, 1);
                    Shot("12-downloads");
                    w.ClosePopups();
                    Prefs.Show(w);
                    await Wait(() => false, 1);
                    var prefs = app.Windows.OfType<Prefs>().FirstOrDefault();
                    Check("preferences window opens", prefs != null);
                    if (prefs != null) { Shot("13-preferences", prefs); prefs.Close(); }

                    var found = Extensions.Installed(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData)).FirstOrDefault(x => x.Name == "Проверочное расширение");
                    Check("extension from Edge is listed with its translated name", found != null);
                    if (found != null)
                    {
                        var problem = await w.SetExtension(found, true);
                        Check("extension turns on", problem == null && Extensions.Popups.ContainsKey(found.Id), problem ?? "");
                        Prefs.Show(w);
                        await Wait(() => false, 1);
                        var p2 = app.Windows.OfType<Prefs>().First();
                        ((System.Windows.Controls.Button)p2.tabs.Children[p2.tabs.Children.Count - 1]).RaiseEvent(new RoutedEventArgs(System.Windows.Controls.Primitives.ButtonBase.ClickEvent));
                        await Wait(() => false, 1);
                        Shot("14-extensions", p2); p2.Close();
                        w.Activate();
                        Shot("15-extension-button");
                        await w.SetExtension(found, false);
                        Check("extension turns off", !Extensions.Popups.ContainsKey(found.Id));
                    }

                    // значки настоящих сайтов (нужен интернет, поэтому только сообщаем)
                    var got = new System.Collections.Generic.List<string>();
                    foreach (var host in new[] { "www.youtube.com", "www.google.com", "www.icloud.com", "ru.wikipedia.org", "github.com", "vk.com", "www.apple.com", "ya.ru" })
                        {
                            await Icons.Find(host);
                            var icon = Icons.Get("https://" + host + "/") as System.Windows.Media.Imaging.BitmapSource;
                            got.Add(host + "=" + (icon == null ? "нет" : icon.PixelWidth + (Icons.NeedsTile(icon) ? " с полями" : "")));
                        }
                    Check("site icons fetched (info)", true, string.Join(" ", got));
                    w.Home();
                    await Wait(() => false, 2);
                    Shot("16-site-icons");

                    // правая кнопка на пустом месте панели открывает меню с настройками
                    w.Activate();
                    SendMessage(new System.Windows.Interop.WindowInteropHelper(w).Handle, 0x00A5, (IntPtr)2, IntPtr.Zero);
                    await Wait(() => false, 1);
                    Check("toolbar menu opens on right click", w.toolbarMenu != null && w.toolbarMenu.IsOpen);
                    if (w.toolbarMenu != null) w.toolbarMenu.IsOpen = false;

                    // боковое меню выезжает и страница возвращается на место
                    w.Select(first);
                    await Wait(() => false, 1);
                    w.ToggleSidebar();
                    await Wait(() => false, 2);
                    Check("sidebar opens and the page stays visible", first.View.Visibility == Visibility.Visible);
                    Shot("17-sidebar");
                    w.ToggleSidebar();
                    await Wait(() => false, 2);

                    // под меню Windows не должна проступать белая линия поверх вкладок
                    Prefs.Show(w);
                    await Wait(() => false, 1);
                    app.Windows.OfType<Prefs>().First().Close();
                    w.Activate();
                    var white = new System.Collections.Generic.List<string>();
                    foreach (var step in new[] { 0, 1, 2 })
                    {
                        if (step > 0) { w.Width = 1000 + step * 37; w.Height = 640 + step * 11; }
                        await Wait(() => false, 1);
                        Shot("18-resized");
                        using (var bmp = new System.Drawing.Bitmap(Path.Combine(outDir, "18-resized.png")))
                            for (int y = 40; y < 61; y++)
                                if (bmp.GetPixel(400, y).R > 250 && bmp.GetPixel(600, y).R > 250) white.Add(step + ":" + y);
                    }
                    w.Width = 1000; w.Height = 640;
                    Check("no white line across the tabs", white.Count == 0, string.Join(" ", white));

                    // окно в фоне и после возвращения: ни синей рамки Windows, ни белой линии
                    string Frame(string name)
                    {
                        Shot(name);
                        var bad = new System.Collections.Generic.List<string>();
                        using (var bmp = new System.Drawing.Bitmap(Path.Combine(outDir, name + ".png")))
                        {
                            for (int y = 40; y < 61; y++)
                                if (bmp.GetPixel(330, y).R > 250 && bmp.GetPixel(520, y).R > 250) bad.Add("line " + y);
                            for (int y = 2; y < 36; y += 4)
                            {
                                var p = bmp.GetPixel(240, y);
                                if (p.B > p.R + 12) bad.Add("blue " + y + " " + p.R + "," + p.G + "," + p.B);
                            }
                            var edge = bmp.GetPixel(0, 300);
                            if (edge.B > edge.R + 40 && edge.G > 150) bad.Add("cyan edge " + edge.R + "," + edge.G + "," + edge.B);
                        }
                        return string.Join("; ", bad);
                    }
                    w.Select(first);
                    var other = new Window { Left = 700, Top = 500, Width = 240, Height = 120, Topmost = true };
                    other.Show(); other.Activate();
                    await Wait(() => false, 2);
                    var background = Frame("19-inactive");
                    Check("no Windows frame while in background", background.Length == 0, background);
                    other.Close(); w.Activate();
                    await Wait(() => false, 2);
                    var back = Frame("20-active-again");
                    Check("no Windows frame after returning", back.Length == 0, back);

                    // своё название и свой значок плитки
                    var tile = Store.Data.Favorites[1];
                    var png = Path.Combine(temp, "own.png");
                    using (var own = new System.Drawing.Bitmap(128, 128))
                    using (var paint = System.Drawing.Graphics.FromImage(own)) { paint.Clear(System.Drawing.Color.SeaGreen); own.Save(png, ImageFormat.Png); }
                    Tiles.Set(tile, "Моё облако", png);
                    w.Home();
                    await Wait(() => false, 1);
                    Check("own tile title and icon are kept", Tiles.Title(tile) == "Моё облако" && Tiles.Icon(tile) != null);
                    Shot("21-own-tile");
                    var editor = new TileEditor(tile, () => { }) { Owner = w };
                    editor.Show();
                    await Task.Delay(600);
                    Check("other windows get the shadow too", Shadow.Of(editor) != null && Shadow.Of(editor).Handle != IntPtr.Zero);
                    await Wait(() => false, 1);
                    Shot("22-tile-editor", editor); editor.Close();
                    Tiles.Set(tile, tile.Title, "");
                    Check("own tile can be reset", Tiles.Title(tile) == "iCloud" && Tiles.Icon(tile) == null);

                    // часто посещаемые: удалить плитку, скрыть раздел, буква вместо значка
                    for (int i = 0; i < 3; i++) { Store.Visit("https://example.com/", "Example"); Store.Visit("https://example.org/", "Organisation"); }
                    var often = Store.Frequent(24).First(x => x.Url == "https://example.org/");
                    Tiles.SetLetter(tile, true);
                    w.Home(); w.ShowFrequent(true);
                    await Wait(() => false, 2);
                    Check("letter instead of the icon is kept", Tiles.Letter(tile));
                    Shot("22b-letter-and-frequent");
                    w.RemoveFrequent(often);
                    Check("frequent site can be removed", Store.Frequent(24).All(x => x.Url != often.Url) && Store.Frequent(24).Any(x => x.Url == "https://example.com/"));
                    w.ShowFrequent(false);
                    await Wait(() => false, 1);
                    Shot("22c-frequent-hidden");
                    w.ShowFrequent(true);
                    Tiles.SetLetter(tile, false);
                    Check("site icon comes back", !Tiles.Letter(tile));

                    // снимок перед сворачиванием: выглядит так же, как живое окно, и убирается после возвращения
                    {
                        var win = w;
                        win.Activate();
                        await Task.Delay(1500);
                        var winCorner = win.PointToScreen(new Point());
                        var winFar = win.PointToScreen(new Point(((FrameworkElement)win.Content).ActualWidth, ((FrameworkElement)win.Content).ActualHeight));
                        const int FrostAround = 40;
                        int winW = (int)(winFar.X - winCorner.X), winH = (int)(winFar.Y - winCorner.Y);
                        System.Drawing.Bitmap Screen_(string name)
                        {
                            var bitmap = new System.Drawing.Bitmap(winW + 2 * FrostAround, winH + 2 * FrostAround);
                            using (var g = System.Drawing.Graphics.FromImage(bitmap)) g.CopyFromScreen((int)winCorner.X - FrostAround, (int)winCorner.Y - FrostAround, 0, 0, bitmap.Size);
                            bitmap.Save(System.IO.Path.Combine(outDir, name + ".png"), System.Drawing.Imaging.ImageFormat.Png);
                            return bitmap;
                        }
                        using var liveShot = Screen_("frost-live");
                        await Frost.Freeze(win);
                        await Task.Delay(500);
                        using var frozenShot = Screen_("frost-frozen");
                        double insideDiff = 0, aroundDiff = 0; int nIn = 0, nOut = 0;
                        for (int x = 0; x < liveShot.Width; x += 4) for (int y = 0; y < liveShot.Height; y += 4)
                        {
                            var p = liveShot.GetPixel(x, y); var q = frozenShot.GetPixel(x, y);
                            var d = (Math.Abs(p.R - q.R) + Math.Abs(p.G - q.G) + Math.Abs(p.B - q.B)) / 3.0;
                            if (x >= FrostAround + 12 && y >= FrostAround + 12 && x < FrostAround + winW - 12 && y < FrostAround + winH - 12) { insideDiff += d; nIn++; }
                            else if (x < FrostAround - 2 || y < FrostAround - 2 || x > FrostAround + winW + 2 || y > FrostAround + winH + 2) { aroundDiff += d; nOut++; }
                        }
                        insideDiff /= nIn; aroundDiff /= nOut;
                        Check("frozen picture looks like the live window " + insideDiff.ToString("0.0"), Frost.IsFrozen(win) && insideDiff < 4);
                        Check("shadow stays aroundDiff the frozen window " + aroundDiff.ToString("0.0"), aroundDiff < 5);
                        await Frost.Thaw(win);
                        await Task.Delay(700);
                        using (var thawed = Screen_("frost-thawed"))
                            Check("window is thawed to its size", Math.Abs(win.PointToScreen(new Point()).X - winCorner.X) < 2 && Math.Abs(win.PointToScreen(new Point()).Y - winCorner.Y) < 2);
                        Frost.Minimize(win);
                        await Task.Delay(900);
                        Check("minimize takes the picture along", win.WindowState == WindowState.Minimized && Frost.IsFrozen(win));
                        win.WindowState = WindowState.Normal;
                        await Task.Delay(1800);
                        Check("picture is removed after restore", !Frost.IsFrozen(win) && Math.Abs(win.PointToScreen(new Point()).X - winCorner.X) < 2);
                    }
                    // развёрнутое окно не должно накрывать панель задач (док) и вылезать за экран
                    w.Activate();
                    w.WindowState = WindowState.Maximized;
                    await Wait(() => false, 1);
                    GetWindowRect(new System.Windows.Interop.WindowInteropHelper(w).Handle, out var rect);
                    var work = System.Windows.Forms.Screen.PrimaryScreen.WorkingArea;
                    Check("maximized window fits the work area", Math.Abs(rect.Left - work.Left) <= 1 && Math.Abs(rect.Top - work.Top) <= 1 && Math.Abs(rect.Right - work.Right) <= 1 && Math.Abs(rect.Bottom - work.Bottom) <= 1,
                        rect.Left + "," + rect.Top + "," + rect.Right + "," + rect.Bottom + " work " + work);
                    Shot("23-maximized");
                    w.WindowState = WindowState.Normal;
                    await Wait(() => false, 1);

                    // полный экран: от клавиши и от самого видео на странице
                    {
                        var h = new System.Windows.Interop.WindowInteropHelper(w).Handle;
                        var screen = System.Windows.Forms.Screen.PrimaryScreen.Bounds;
                        bool Covers()
                        {
                            GetWindowRect(h, out var r);
                            return Math.Abs(r.Left - screen.Left) <= 1 && Math.Abs(r.Top - screen.Top) <= 1 && Math.Abs(r.Right - screen.Right) <= 1 && Math.Abs(r.Bottom - screen.Bottom) <= 1;
                        }
                        GetWindowRect(h, out var normal);
                        w.ToggleFullScreen();
                        await Wait(() => false, 1);
                        Check("F11 covers the whole screen", Covers() && w.IsFullScreen);
                        w.ToggleFullScreen();
                        await Wait(() => false, 1);
                        GetWindowRect(h, out var after);
                        Check("leaving full screen restores the window", !w.IsFullScreen && after.Left == normal.Left && after.Top == normal.Top && after.Right == normal.Right && after.Bottom == normal.Bottom);
                        var page = w.tabs.FirstOrDefault(x => !x.StartPage && x.Core != null);
                        if (page != null)
                        {
                            w.Select(page);
                            await Wait(() => false, 1);
                            // настоящий щелчок по странице: без него браузер полный экран не даёт
                            await page.Core.ExecuteScriptAsync("window.why='';document.onclick=function(){document.documentElement.requestFullscreen().catch(function(e){window.why=e.message})}");
                            w.Activate();
                            var middle = page.View.PointToScreen(new Point(page.View.ActualWidth / 2, page.View.ActualHeight / 2));
                            System.Windows.Forms.Cursor.Position = new System.Drawing.Point((int)middle.X, (int)middle.Y);
                            await Task.Delay(300);
                            Click(2, 0, 0, 0, IntPtr.Zero); Click(4, 0, 0, 0, IntPtr.Zero);
                            await Wait(() => w.IsFullScreen, 5);
                            await Wait(() => false, 1);
                            Check("page full screen covers the whole screen", w.IsFullScreen && Covers() && page.View.ActualHeight > w.ActualHeight - 2,
                                page.View.ActualHeight + " of " + w.ActualHeight + " element=" + page.Core.ContainsFullScreenElement + " current=" + (w.current == page) + " start=" + page.StartPage + " " + await page.Core.ExecuteScriptAsync("window.why"));
                            Shot("24-fullscreen");
                            await page.Core.ExecuteScriptAsync("document.exitFullscreen()");
                            await Wait(() => !w.IsFullScreen, 5);
                            Check("page leaves full screen", !w.IsFullScreen);
                        }
                        else Check("there is a page to test full screen", false);
                    }
                    // «Избранное» остаётся первой вкладкой, сайт из него открывается рядом
                    var two = new BrowserWindow { Left = 0, Top = 0, Width = 1000, Height = 640, Topmost = true };
                    two.Show(); two.Activate();
                    await Wait(() => false, 2);
                    var home = two.current;
                    var count = two.tabs.Count;
                    Check("a new window starts with the home tab", home.Home && home.StartPage);
                    two.lastDissolve = null;
                    two.Go(Page("home", "Из избранного", "#22bb66"));
                    var middle = two.current.Veiled && two.current.View.Margin.Left < -two.content.ActualWidth;
                    double seen = 0;
                    for (int i = 0; i < 150 && two.current.Veiled; i++) { if (two.dissolve.IsVisible && two.dissolve.Opacity > 0.05 && two.dissolve.Opacity < 0.95) seen++; await Task.Delay(30); }
                    await Wait(() => two.current.Title == "Из избранного" && !two.current.Veiled);
                    var green = false;
                    if (two.lastDissolve is System.Windows.Media.Imaging.BitmapSource src)
                    {
                        var bgra = new System.Windows.Media.Imaging.FormatConvertedBitmap(src, System.Windows.Media.PixelFormats.Bgra32, null, 0);
                        var px = new byte[4];
                        bgra.CopyPixels(new Int32Rect(src.PixelWidth - 40, src.PixelHeight - 40, 1, 1), px, 4, 0);
                        green = px[1] > 140 && px[2] < 90;
                    }
                    Check("site from the home tab opens next to it", two.tabs.Count == count + 1 && two.current != home && home.StartPage && home.Url == "" && two.tabs.IndexOf(home) < two.tabs.IndexOf(two.current),
                        two.tabs.Count + " " + home.StartPage);
                    Check("site is drawn off screen, then dissolves over the start page", middle && green && seen > 2 && two.current.View.Visibility == Visibility.Visible && two.current.View.Margin.Left == 0 && !two.dissolve.IsVisible,
                        middle + " " + green + " " + seen);
                    var clock = System.Diagnostics.Stopwatch.StartNew();
                    two.ToggleOverview();
                    while (two.overview.Visibility != Visibility.Visible && clock.ElapsedMilliseconds < 3000) await Task.Delay(10);
                    Check("tab overview button answers at once", clock.ElapsedMilliseconds < 400, clock.ElapsedMilliseconds + " ms");
                    two.Close();

                    // каждая новая вкладка: User-Agent Safari и полоса прокрутки поверх страницы, даже при строгом CSP
                    const string look = "(() => { const b = document.querySelector('mac-scrollbar[data-axis=y]'); return b && getComputedStyle(b).display !== 'none' ? Math.round(b.getBoundingClientRect().left) + '' : 'none'; })()";
                    foreach (var csp in new[] { "", "<meta http-equiv='Content-Security-Policy' content=\"style-src 'none'\">" })
                    {
                        var file = Path.Combine(Store.Root, csp.Length == 0 ? "bars.html" : "bars-csp.html");
                        File.WriteAllText(file, "<!doctype html><meta charset='utf-8'>" + csp + "<title>Полосы" + csp.Length + "</title><body>x" + string.Concat(Enumerable.Repeat("<br>", 200)) + "</body>");
                        var tab = w.NewTab(new Uri(file).AbsoluteUri, true);
                        await Wait(() => tab.Title == "Полосы" + csp.Length);
                        await Task.Delay(400);
                        var stillBars = await tab.Core.ExecuteScriptAsync("navigator.userAgent + '|' + (innerWidth - document.documentElement.clientWidth) + '|' + " + look);
                        await tab.Core.ExecuteScriptAsync("scrollTo(0, 800)");
                        await Task.Delay(250);
                        var during = await tab.Core.ExecuteScriptAsync(look + " + '/' + (innerWidth - 15)");
                        Shot("25-scrollbar" + csp.Length, w);
                        await Task.Delay(1800);
                        var after = await tab.Core.ExecuteScriptAsync(look);
                        var parts = during.Trim('"').Split('/');
                        Check("new tab has Safari agent, scrollbar takes no space " + csp.Length, stillBars == "\"" + BrowserWindow.SafariAgent + "|0|none\"", stillBars);
                        Check("scrollbar shows while scrolling and then hides " + csp.Length, parts[0] == parts[1] && after == "\"none\"", during + " " + after);
                    }
                    // блоки внутри страницы: обычный, со своей полосой сайта и со спрятанной
                    var inner = Path.Combine(Store.Root, "inner.html");
                    File.WriteAllText(inner, "<!doctype html><meta charset='utf-8'><title>Блоки</title><style>div.s{width:200px;height:100px;overflow:auto}div.s p{height:600px}#own::-webkit-scrollbar{width:12px}#hid::-webkit-scrollbar{display:none}</style><div class='s' id='a'><p></p></div><div class='s' id='own'><p></p></div><div class='s' id='hid'><p></p></div>");
                    var blocks = w.NewTab(new Uri(inner).AbsoluteUri, true);
                    await Wait(() => blocks.Title == "Блоки");
                    await Task.Delay(400);
                    var widths = await blocks.Core.ExecuteScriptAsync("['a','own','hid'].map(i => { const d = document.getElementById(i); return d.offsetWidth - d.clientWidth; }).join()");
                    Check("site keeps its own scrollbar", widths == "\"0,12,0\"", widths);
                    foreach (var one in new[] { ("a", true), ("own", false), ("hid", false) })
                    {
                        await Task.Delay(1500);
                        await blocks.Core.ExecuteScriptAsync("document.getElementById('" + one.Item1 + "').scrollTop = 100");
                        await Task.Delay(250);
                        var barNow = await blocks.Core.ExecuteScriptAsync(look);
                        Check("inner block " + one.Item1 + " scrollbar", (barNow != "\"none\"") == one.Item2, barNow);
                    }
                    Store.Data.UserAgent = "Custom/1.0";
                    var custom = w.NewTab(Page("agent", "Свой агент", "#fff"), true);
                    await Wait(() => custom.Title == "Свой агент");
                    var named = await custom.Core.ExecuteScriptAsync("navigator.userAgent");
                    Check("agent can be overridden", named == "\"Custom/1.0\"", named);
                    Store.Data.UserAgent = null;

                    // тень: отдельное окно прямо под своим, шире него
                    w.Activate();
                    await Task.Delay(500);
                    var under = Shadow.Of(w)?.Handle ?? IntPtr.Zero;
                    var mine = new System.Windows.Interop.WindowInteropHelper(w).Handle;
                    var shadowOk = under != IntPtr.Zero && ShadowCheck.IsWindowVisible(under) && ShadowCheck.GetWindow(mine, 2) == under
                        && ShadowCheck.GetWindowRect(under, out var sr) && ShadowCheck.GetWindowRect(mine, out var or) && sr.Left < or.Left && sr.Bottom > or.Bottom;
                    Check("soft shadow lies right under the window", shadowOk, under.ToString());
                    System.Windows.Input.Keyboard.ClearFocus();
                    await Task.Delay(300);
                    w.FocusAddress();
                    await Task.Delay(600);
                    Check("long address is shown from its start", w.address.HorizontalOffset == 0 && w.address.SelectionLength == w.address.Text.Length, w.address.HorizontalOffset.ToString());

                    // снимок с полями на белом фоне, чтобы тень было видно
                    var sheet = new Window { WindowStyle = WindowStyle.None, ResizeMode = ResizeMode.NoResize, Background = System.Windows.Media.Brushes.White, Left = 0, Top = 0, Width = 1024, Height = 700, ShowInTaskbar = false };
                    sheet.Show();
                    var old = new Rect(w.Left, w.Top, w.Width, w.Height);
                    w.Left = 130; w.Top = 100; w.Width = 760; w.Height = 460;
                    w.Activate();
                    await Task.Delay(700);
                {
                    // край окна: стрелки чуть снаружи и чуть внутри, и окно тянется мышью
                    var g_h = new System.Windows.Interop.WindowInteropHelper(w).Handle;
                    GripProbe.GetWindowRect(g_h, out var g_a);
                    int g_y = (g_a.Top + g_a.Bottom) / 2;
                    var g_outside = GripProbe.At(g_a.Right + 4, g_y);
                    var g_inside = GripProbe.At(g_a.Right - 2, g_y);
                    Check("resize grip just outside and inside the edge", g_outside != g_h && g_inside == g_outside && GripProbe.GetWindow(g_outside, 4) == g_h, g_outside + " " + g_inside);
                    await Task.Run(() => GripProbe.Drag(g_a.Right + 4, g_y, 60, 0));
                    await Task.Delay(500);
                    GripProbe.GetWindowRect(g_h, out var g_b);
                    Check("dragging the grip resizes the window", g_b.Right - g_a.Right > 40 && g_b.Left == g_a.Left, g_a.Left + ".." + g_a.Right + " -> " + g_b.Left + ".." + g_b.Right);
                }
                    void Around(string name)
                    {
                        var m = PresentationSource.FromVisual(w).CompositionTarget.TransformToDevice;
                        using (var bmp = new System.Drawing.Bitmap((int)((w.ActualWidth + 120) * m.M11), (int)((w.ActualHeight + 140) * m.M22)))
                        {
                            var p = w.PointToScreen(new Point(-60, -60));
                            using (var g = System.Drawing.Graphics.FromImage(bmp)) g.CopyFromScreen((int)p.X, (int)p.Y, 0, 0, bmp.Size);
                            bmp.Save(Path.Combine(outDir, name + ".png"), ImageFormat.Png);
                        }
                    }
                    Around("26-shadow");
                    sheet.Activate();
                    w.Topmost = true; await Task.Delay(100); w.Topmost = false;
                    sheet.Activate();
                    await Task.Delay(500);
                    Around("27-shadow-inactive");
                    sheet.Close();
                    w.Left = old.X; w.Top = old.Y; w.Width = old.Width; w.Height = old.Height;
                    w.Activate();
                    await Task.Delay(300);

                    // ссылка из другой программы приходит в уже открытое окно
                    Single.Listen(w.Dispatcher, Single.Open);
                    await Task.Delay(300);
                    var opened = Application.Current.Windows.OfType<BrowserWindow>().Sum(x => x.tabs.Count);
                    var link = Page("outside", "Ссылка снаружи", "#ffe");
                    var sent = await Task.Run(() => Single.Send(link));
                    await Wait(() => Application.Current.Windows.OfType<BrowserWindow>().Any(x => x.current?.Title == "Ссылка снаружи"));
                    Check("link from another program opens a tab", sent && Application.Current.Windows.OfType<BrowserWindow>().Sum(x => x.tabs.Count) == opened + 1, sent + " " + opened);

                    DefaultBrowser.Register();
                    using (var reg = Microsoft.Win32.Registry.CurrentUser.OpenSubKey(@"Software\Clients\StartMenuInternet\MacSafari\Capabilities\URLAssociations"))
                    using (var cmd = Microsoft.Win32.Registry.CurrentUser.OpenSubKey(@"Software\Classes\MacSafariHTML\shell\open\command"))
                        Check("registered as a web browser", reg?.GetValue("https") as string == "MacSafariHTML" && (cmd?.GetValue("") as string ?? "").EndsWith("\"%1\""), cmd?.GetValue("") as string ?? "none");

                    Check("iCloud extension loads", ICloud.Status == "подключено", ICloud.Status + " " + ICloud.PopupUrl);

                    ICloud.Forget();
                    await ICloud.Load(first.Core.Profile);
                    Check("iCloud extension loads a second time", ICloud.Status == "подключено", ICloud.Status);

                    var priv = new BrowserWindow(true, Page("private", "Частная", "#eee"));
                    priv.Show();
                    await Wait(() => priv.current.Title == "Частная");
                    Check("private window loads", priv.current.Title == "Частная", priv.current.Title);
                    Check("private page stays out of history", !Store.Data.History.Any(h => h.Title == "Частная"));
                    Shot("24-private", priv);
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
    static class GripProbe
    {
        [System.Runtime.InteropServices.StructLayout(System.Runtime.InteropServices.LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
        [System.Runtime.InteropServices.StructLayout(System.Runtime.InteropServices.LayoutKind.Sequential)] public struct POINT { public int X, Y; }
        [System.Runtime.InteropServices.DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT r);
        [System.Runtime.InteropServices.DllImport("user32.dll")] public static extern IntPtr GetWindow(IntPtr h, uint cmd);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern IntPtr WindowFromPoint(POINT p);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern bool SetCursorPos(int x, int y);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern void mouse_event(uint flags, int dx, int dy, uint data, IntPtr extra);
        public static IntPtr At(int x, int y) => WindowFromPoint(new POINT { X = x, Y = y });
        public static void Drag(int x, int y, int dx, int dy)
        {
            SetCursorPos(x, y); System.Threading.Thread.Sleep(150);
            mouse_event(2, 0, 0, 0, IntPtr.Zero); System.Threading.Thread.Sleep(200);
            for (int i = 1; i <= 6; i++) { SetCursorPos(x + dx * i / 6, y + dy * i / 6); mouse_event(1, 0, 0, 0, IntPtr.Zero); System.Threading.Thread.Sleep(50); }
            mouse_event(4, 0, 0, 0, IntPtr.Zero);
        }
    }
}
