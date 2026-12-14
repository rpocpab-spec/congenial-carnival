using System;
using System.IO;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace MacExplorer
{
    static class SelfTest
    {
        public static async void Run(string outDir)
        {
            Directory.CreateDirectory(outDir);
            var log = Path.Combine(outDir, "log.txt");
            File.WriteAllText(log, "font: " + Assets.Font.Source + "\n");
            int failed = 0;
            void Check(string what, bool ok) { if (!ok) failed++; File.AppendAllText(log, (ok ? "ok   " : "FAIL ") + what + "\n"); }
            try
            {
                FileOps.Quiet = true;
                var root = Path.Combine(Path.GetTempPath(), "Загрузки");
                if (Directory.Exists(root)) Directory.Delete(root, true);
                foreach (var d in new[] { "Проекты", "Фото отпуска", "Архив" }) Directory.CreateDirectory(Path.Combine(root, d));
                File.WriteAllText(Path.Combine(root, "Проекты", "план.txt"), "план");
                foreach (var f in new[] { "Отчёт.pdf", "заметки.txt", "setup.exe", "таблица.xlsx" })
                    File.WriteAllBytes(Path.Combine(root, f), new byte[f.Length * 31337]);
                var pix = new byte[200 * 150 * 4];
                for (int i = 0; i < pix.Length; i += 4) { pix[i] = (byte)(i / 800 % 256); pix[i + 1] = 140; pix[i + 2] = 60; pix[i + 3] = 255; }
                var enc = new PngBitmapEncoder();
                enc.Frames.Add(BitmapFrame.Create(BitmapSource.Create(200, 150, 96, 96, PixelFormats.Bgra32, null, pix, 800)));
                using (var s = File.Create(Path.Combine(root, "закат.png"))) enc.Save(s);

                // в проверке меню рабочего стола включается только там, где его проверяют
                using (var k = Microsoft.Win32.Registry.CurrentUser.CreateSubKey(@"Software\MacExplorer")) k.SetValue("DesktopMenuAsked", 1);

                var w = new MainWindow(root) { Width = 971, Height = 436 };
                w.Show();
                var names = new[] { "icons", "list", "columns", "gallery" };
                for (int v = 0; v < 4; v++)
                {
                    w.SetView(v);
                    await w.Loaded_;
                    await Task.Delay(700);
                    w.SelectIndex(v == 2 ? 2 : 1);
                    await Task.Delay(900);
                    Check("view " + names[v] + " items=" + w.Items.Count, w.Items.Count == 8);
                    Shot(w, Path.Combine(outDir, names[v] + ".png"));
                }
                w.SetView(1);
                await Task.Delay(500);
                w.SelectIndex(3);
                w.BeginRename();
                await Task.Delay(700);
                var box = System.Windows.Input.Keyboard.FocusedElement as System.Windows.Controls.TextBox;
                Check("rename editor shows the name: " + box?.Text, box != null && box.Text.Length > 0 && box.SelectionLength > 0);
                Shot(w, Path.Combine(outDir, "rename.png"));
                System.Windows.Input.Keyboard.ClearFocus();
                await Task.Delay(300);
                var folder = w.Items.First(i => i.Name == "Проекты");
                w.ToggleFolder(folder);
                await Task.Delay(500);
                Check("disclosure expands folder", folder.IsExpanded);
                Shot(w, Path.Combine(outDir, "tree.png"));
                w.ToggleFolder(folder);
                await Task.Delay(300);
                w.Open(Environment.GetFolderPath(Environment.SpecialFolder.MyDocuments));
                await Task.Delay(700);
                Check("sidebar follows folder", w.Sidebar.SelectedItem != null);
                Shot(w, Path.Combine(outDir, "documents.png"));
                w.Open(root);
                await Task.Delay(700);
                Check("row height 19", w.ListMode.ItemContainerGenerator.ContainerFromIndex(0) is System.Windows.Controls.ListViewItem row && row.ActualHeight + row.Margin.Top + row.Margin.Bottom == 19);
                var keep = w.SidebarSizeNow;
                for (int size = 0; size < 3; size++)
                {
                    w.SetSidebarSize(size);
                    await Task.Delay(300);
                    var item = w.Sidebar.Items.Cast<System.Windows.Controls.ListBoxItem>().First(li => li.Tag is string);
                    Check("sidebar size " + size + " " + item.ActualHeight, item.ActualHeight == MainWindow.SidebarSizes[size].Row);
                    Shot(w, Path.Combine(outDir, "sidebar" + size + ".png"));
                }
                // переключение так, как это делает человек: шестерёнка -> пункт -> вложенный список
                w.SetSidebarSize(2);
                var menu = w.ActionMenu();
                menu.PlacementTarget = w.Toolbar;
                menu.IsOpen = true;
                await Task.Delay(400);
                var sizes = menu.Items.OfType<System.Windows.Controls.MenuItem>().First(x => (x.Header as string) == "Размер значков бокового меню");
                sizes.IsSubmenuOpen = true;
                await Task.Delay(400);
                var middle = (System.Windows.Controls.MenuItem)sizes.Items[1];
                Check("sidebar size submenu opens", middle.IsVisible && middle.ActualHeight > 0);
                middle.RaiseEvent(new RoutedEventArgs(System.Windows.Controls.MenuItem.ClickEvent));
                menu.IsOpen = false;
                await Task.Delay(300);
                Check("choosing a size in the menu applies it", w.SidebarSizeNow == 1);
                w.SetSidebarSize(keep);
                w.WindowState = WindowState.Maximized;
                await Task.Delay(900);
                Check("full screen hides title row", w.Lights.Visibility == Visibility.Collapsed && w.Toolbar.ActualHeight == 34);
                Shot(w, Path.Combine(outDir, "maximized.png"));
                w.SetTitleRow(true);
                w.UpdateLayout(); // без паузы: курсор на тестовой машине стоит посреди окна и снова скрыл бы строку
                Check("top edge brings title row back", w.Lights.Visibility == Visibility.Visible && w.Toolbar.ActualHeight == 54);
                w.WindowState = WindowState.Normal;
                await Task.Delay(900);
                Check("restore shows title row", w.Lights.Visibility == Visibility.Visible);
                // F11: окно занимает весь экран и возвращается на место
                {
                    var at = w.PointToScreen(new Point());
                    var size = new Size(w.ActualWidth, w.ActualHeight);
                    w.ToggleFullScreen();
                    await Task.Delay(900);
                    var screen = System.Windows.Forms.Screen.PrimaryScreen.Bounds;
                    var corner = w.PointToScreen(new Point());
                    var other = w.PointToScreen(new Point(w.ActualWidth, w.ActualHeight));
                    Check("F11 covers the whole screen " + corner + " " + other, Math.Abs(corner.X - screen.Left) <= 1 && Math.Abs(corner.Y - screen.Top) <= 1
                        && Math.Abs(other.X - screen.Right) <= 1 && Math.Abs(other.Y - screen.Bottom) <= 1);
                    Shot(w, Path.Combine(outDir, "fullscreen.png"));
                    w.ToggleFullScreen();
                    await Task.Delay(900);
                    var back = w.PointToScreen(new Point());
                    Check("leaving full screen restores the window", Math.Abs(back.X - at.X) <= 1 && Math.Abs(back.Y - at.Y) <= 1 && Math.Abs(w.ActualWidth - size.Width) <= 1 && Math.Abs(w.ActualHeight - size.Height) <= 1
                        && w.Lights.Visibility == Visibility.Visible);
                }
                // снимок перед сворачиванием: выглядит так же, как живое окно, и убирается после возвращения
                {
                    var win = w;
                    win.Activate();
                    await Task.Delay(1500);
                    var corner = win.PointToScreen(new Point());
                    var far = win.PointToScreen(new Point(((FrameworkElement)win.Content).ActualWidth, ((FrameworkElement)win.Content).ActualHeight));
                    const int Around = 40;
                    int sw = (int)(far.X - corner.X), sh = (int)(far.Y - corner.Y);
                    System.Drawing.Bitmap Screen_(string name)
                    {
                        var bitmap = new System.Drawing.Bitmap(sw + 2 * Around, sh + 2 * Around);
                        using (var g = System.Drawing.Graphics.FromImage(bitmap)) g.CopyFromScreen((int)corner.X - Around, (int)corner.Y - Around, 0, 0, bitmap.Size);
                        bitmap.Save(System.IO.Path.Combine(outDir, name + ".png"), System.Drawing.Imaging.ImageFormat.Png);
                        return bitmap;
                    }
                    using var live = Screen_("frost-live");
                    // яркость под окном и на краю увеличенного окна: по ним видно, равна ли нарисованная тень настоящей и нет ли рамки
                    string Probe(System.Drawing.Bitmap b) => "below=" + string.Join(",", new[] { 3, 8, 16, 30 }.Select(dy => (int)(b.GetPixel(b.Width / 2, Around + sh + dy).GetBrightness() * 255)));
                    await Frost.Freeze(win);
                    await Task.Delay(500);
                    using var frozen = Screen_("frost-frozen");
                    double inside = 0, around = 0; int inner = 0, outer = 0;
                    for (int x = 0; x < live.Width; x += 4) for (int y = 0; y < live.Height; y += 4)
                    {
                        var p = live.GetPixel(x, y); var q = frozen.GetPixel(x, y);
                        var d = (Math.Abs(p.R - q.R) + Math.Abs(p.G - q.G) + Math.Abs(p.B - q.B)) / 3.0;
                        if (x >= Around + 12 && y >= Around + 12 && x < Around + sw - 12 && y < Around + sh - 12) { inside += d; inner++; }
                        else if (x < Around - 2 || y < Around - 2 || x > Around + sw + 2 || y > Around + sh + 2) { around += d; outer++; }
                    }
                    inside /= inner; around /= outer;
                    Check("frozen picture looks like the live window " + inside.ToString("0.0"), Frost.IsFrozen(win) && inside < 4);
                    Check("shadow stays around the frozen window " + around.ToString("0.0"), around < 5);
                    File.AppendAllText(log, "info shadow live " + Probe(live) + " frozen " + Probe(frozen) + "\n");
                    var thawing = Frost.Thaw(win);
                    var steps = new System.Collections.Generic.List<string>();
                    var clock = System.Diagnostics.Stopwatch.StartNew();
                    while (clock.ElapsedMilliseconds < 900)
                    {
                        using (var shot = Screen_("frost-thawing")) steps.Add(clock.ElapsedMilliseconds + ":" + Probe(shot).Split('=')[1].Split(',')[1]);
                        await Task.Delay(30);
                    }
                    File.AppendAllText(log, "info shadow while thawing " + string.Join(" ", steps) + "\n");
                    await thawing;
                    using (var back = Screen_("frost-thawed"))
                        Check("window is back to its size", Math.Abs(win.PointToScreen(new Point()).X - corner.X) < 2 && Math.Abs(win.PointToScreen(new Point()).Y - corner.Y) < 2);
                    Frost.Minimize(win);
                    await Task.Delay(900);
                    Check("minimize takes the picture along", win.WindowState == WindowState.Minimized && Frost.IsFrozen(win));
                    win.WindowState = WindowState.Normal;
                    await Task.Delay(1800);
                    Check("picture is removed after restore", !Frost.IsFrozen(win) && Math.Abs(win.PointToScreen(new Point()).X - corner.X) < 2);
                }
                // настоящий снимок экрана: за окном яркий фон, чтобы увидеть размытие
                var behind = new Window { WindowStyle = WindowStyle.None, Left = 0, Top = 0, Width = 1024, Height = 560,
                    Background = new LinearGradientBrush(new GradientStopCollection { new GradientStop(Colors.Red, 0), new GradientStop(Colors.Lime, 0.15), new GradientStop(Colors.Blue, 0.3), new GradientStop(Colors.Yellow, 1) }, 90) };
                behind.Show();
                w.Left = 20; w.Top = 20; w.Topmost = true; w.Activate();
                await Task.Delay(1500);
                File.AppendAllText(log, "translucent=" + w.Translucent + " build=" + Environment.OSVersion.Version.Build + "\n");
                try
                {
                    using var shot = new System.Drawing.Bitmap(971, 460);
                    using (var g = System.Drawing.Graphics.FromImage(shot)) g.CopyFromScreen(20, 20, 0, 0, shot.Size);
                    shot.Save(Path.Combine(outDir, "screen.png"));
                }
                catch (Exception ex) { File.AppendAllText(log, "no screen capture: " + ex.Message + "\n"); }
                behind.Close(); w.Topmost = false;
                w.Left = 60; w.Top = 60; w.Width = 760; w.Height = 460;
                w.Activate();
                await Task.Delay(700);
                {
                    // край окна: стрелки чуть снаружи и чуть внутри, и окно тянется мышью
                    var g_h = new System.Windows.Interop.WindowInteropHelper(w).Handle;
                    GripProbe.GetWindowRect(g_h, out var g_a);
                    int g_y = (g_a.Top + g_a.Bottom) / 2;
                    var g_outside = GripProbe.At(g_a.Right + 4, g_y);
                    var g_inside = GripProbe.At(g_a.Right - 2, g_y);
                    Check("resize grip just outside and inside the edge " + g_outside + " " + g_inside, g_outside != g_h && g_inside == g_outside && GripProbe.GetWindow(g_outside, 4) == g_h);
                    await Task.Run(() => GripProbe.Drag(g_a.Right + 4, g_y, 60, 0));
                    await Task.Delay(500);
                    GripProbe.GetWindowRect(g_h, out var g_b);
                    Check("dragging the grip resizes the window " + g_a.Left + ".." + g_a.Right + " -> " + g_b.Left + ".." + g_b.Right, g_b.Right - g_a.Right > 40 && g_b.Left == g_a.Left);
                }
                var info = new InfoWindow(new System.Collections.Generic.List<string> { Path.Combine(root, "заметки.txt") }, null);
                info.Show();
                await Task.Delay(1000);
                Shot(info, Path.Combine(outDir, "info.png"));
                // тень: у каждого окна программы, в том числе у «Свойств»
                Check("soft shadow under the main window", Shadow.Of(w) is Shadow ms && ms.Handle != IntPtr.Zero);
                Check("soft shadow under the info window", Shadow.Of(info) is Shadow fs && fs.Handle != IntPtr.Zero);
                {
                    // свернули: тень уходит сразу и возвращается только после анимации Dock
                    await Task.Delay(600);
                    var h = new System.Windows.Interop.WindowInteropHelper(info).Handle;
                    var sh = Shadow.Of(info).Handle;
                    var shBefore = ShadowProbe.IsWindowVisible(sh);
                    info.WindowState = WindowState.Minimized;
                    await Task.Delay(400);
                    var away = !ShadowProbe.IsWindowVisible(sh);
                    info.WindowState = WindowState.Normal;
                    await Task.Delay(150);
                    var waits = !ShadowProbe.IsWindowVisible(sh);
                    await Task.Delay(900);
                    var again = ShadowProbe.IsWindowVisible(sh);
                    Check("shadow leaves and returns with its window " + shBefore + away + waits + again, shBefore && away && waits && again);
                }
                info.Activate();
                await Task.Delay(300);
                Shot(info, Path.Combine(outDir, "info.png"));
                info.Close();

                var made = FileOps.NewFolder(root);
                Check("new folder", Directory.Exists(made));
                var renamed = FileOps.Rename(made, "Готово");
                Check("rename folder", Directory.Exists(renamed) && !Directory.Exists(made));
                var note = Path.Combine(root, "заметки.txt");
                {
                    // имя занято: свои ответы вместо окна
                    var from = Directory.CreateDirectory(Path.Combine(root, "откуда")).FullName;
                    var to = Directory.CreateDirectory(Path.Combine(root, "куда")).FullName;
                    var a = Path.Combine(from, "а.txt");
                    var b = Path.Combine(to, "а.txt");
                    File.WriteAllText(a, "новый");
                    File.WriteAllText(b, "старый");
                    var real = FileOps.Ask;
                    var say = Clash.Skip;
                    int asked = 0;
                    FileOps.Ask = (src, name, many, merge, move) => { asked++; return (say, false); };
                    FileOps.Transfer(new[] { a }, to, false);
                    Check("conflict: skip", File.ReadAllText(b) == "старый" && asked == 1);
                    say = Clash.KeepBoth;
                    FileOps.Transfer(new[] { a }, to, false);
                    Check("conflict: keep both", File.ReadAllText(b) == "старый" && Directory.GetFiles(to).Length == 2);
                    say = Clash.Replace;
                    FileOps.Transfer(new[] { a }, to, false);
                    Check("conflict: replace leaves no leftovers", File.ReadAllText(b) == "новый" && Directory.GetFileSystemEntries(to).Length == 2);
                    Directory.CreateDirectory(Path.Combine(from, "п"));
                    Directory.CreateDirectory(Path.Combine(to, "п"));
                    File.WriteAllText(Path.Combine(from, "п", "1.txt"), "1");
                    File.WriteAllText(Path.Combine(to, "п", "2.txt"), "2");
                    say = Clash.Merge;
                    FileOps.Transfer(new[] { Path.Combine(from, "п") }, to, true);
                    Check("conflict: merge folders", Directory.GetFiles(Path.Combine(to, "п")).Length == 2 && !Directory.Exists(Path.Combine(from, "п")));
                    FileOps.Ask = real;
                    var dialog = ConflictDialog.Build(a, "а.txt", true, false, false, out _);
                    dialog.Show();
                    await Task.Delay(500);
                    Shot(dialog, Path.Combine(outDir, "conflict.png"));
                    dialog.Close();
                    Directory.Delete(from, true);
                    Directory.Delete(to, true);
                }
                FileOps.Transfer(new[] { note }, renamed, false);
                Check("copy", File.Exists(note) && File.Exists(Path.Combine(renamed, "заметки.txt")));
                FileOps.Transfer(new[] { note }, root, false);
                Check("duplicate", File.Exists(Path.Combine(root, "заметки — копия.txt")));
                FileOps.Transfer(new[] { Path.Combine(root, "Отчёт.pdf") }, renamed, true);
                Check("move", !File.Exists(Path.Combine(root, "Отчёт.pdf")) && File.Exists(Path.Combine(renamed, "Отчёт.pdf")));
                bool refused = false;
                try { FileOps.Rename(note, "setup.exe"); } catch (IOException) { refused = true; }
                Check("rename does not overwrite", refused);
                refused = false;
                try { FileOps.Transfer(new[] { renamed }, renamed, false); } catch (IOException) { refused = true; }
                Check("folder into itself refused", refused);
                FileOps.Trash(new[] { renamed });
                Check("trash", !Directory.Exists(renamed));
                FileOps.Zip(new System.Collections.Generic.List<string> { Path.Combine(root, "Проекты") }, Path.Combine(root, "Архив"));
                Check("zip", File.Exists(Path.Combine(root, "Архив", "Проекты.zip")));
                var packed = Path.Combine(root, "Архив", "Проекты.zip");
                var first = FileOps.Unzip(packed);
                Check("unzip single folder: " + first, first.EndsWith("Архив\\Проекты") && File.Exists(Path.Combine(first, "план.txt")));
                Check("unzip again does not overwrite", FileOps.Unzip(packed).EndsWith("Проекты 2"));
                Check("search", Item.Search(root, "план", false, default).Any(i => i.Name == "план.txt"));
                await Task.Delay(1500);
                Check("auto refresh", w.Items.Count == 8);
                w.Open(Path.Combine(root, "Проекты"));
                await w.Loaded_;
                Check("navigate", w.Items.Count == 1);

                var handle = new System.Windows.Interop.WindowInteropHelper(w).Handle;
                var bar = GetMenu(handle);
                Check("native menu", bar != IntPtr.Zero && GetMenuItemCount(bar) == 6);
                var titles = new System.Text.StringBuilder();
                for (int n = 0; n < 6; n++) { var t = new System.Text.StringBuilder(64); GetMenuString(bar, n, t, 64, 0x400); titles.Append(t).Append(' '); }
                Check("menu titles: " + titles, titles.ToString().StartsWith("Файл "));
                SendMessage(handle, 0x0111, (IntPtr)GetMenuItemID(GetSubMenu(bar, 2), 0), IntPtr.Zero); // Вид > Значки
                await Task.Delay(700);
                Check("menu command switches view", w.CurrentView == 0);

                // то, что происходит при обычной работе: переход по папкам, смена активного окна, меню;
                // затем принудительные перерисовки. Без защиты (menu-raw) меню видно поверх панели.
                w.Left = 20; w.Top = 20; w.Topmost = true; w.Activate();
                async Task Snap(string name)
                {
                    await Task.Delay(600);
                    using var shot = new System.Drawing.Bitmap(971, 70);
                    using (var g = System.Drawing.Graphics.FromImage(shot)) g.CopyFromScreen((int)w.Left, (int)w.Top, 0, 0, shot.Size);
                    shot.Save(Path.Combine(outDir, name + ".png"));
                }
                foreach (var hide in new[] { false, true })
                {
                    MainWindow.HideMenuPaint = hide;
                    var tag = hide ? "menu-hidden" : "menu-raw";
                    w.Open(Path.Combine(root, "Проекты"));
                    await w.Loaded_;
                    w.Open(root);
                    await w.Loaded_;
                    var other = new Window { Width = 200, Height = 100, Left = 600, Top = 400 };
                    other.Show(); other.Activate();
                    await Snap(tag + "-inactive");   // как на снимке пользователя: активно другое окно
                    other.Close(); w.Activate();
                    SendMessage(handle, 0x0117, GetMenu(handle), IntPtr.Zero);
                    await Snap(tag);
                    DrawMenuBar(handle);
                    await Snap(tag + "-forced");
                    SendMessage(handle, 0x0086, IntPtr.Zero, IntPtr.Zero);
                    SendMessage(handle, 0x0086, (IntPtr)1, IntPtr.Zero);
                    await Snap(tag + "-activate");
                    // убрать следы принудительной перерисовки перед следующим проходом
                    w.WindowState = WindowState.Minimized;
                    await Task.Delay(500);
                    w.WindowState = WindowState.Normal;
                    await Task.Delay(500);
                }
                w.Topmost = false;
                Check("window frame is still drawn by DWM", Composed(handle));
                // для сравнения: окно, которое перехватывает WM_NCPAINT (как было в прошлой сборке)
                var probe = new Window { Width = 300, Height = 120, Title = "probe" };
                probe.Show();
                await Task.Delay(500);
                var ph = new System.Windows.Interop.WindowInteropHelper(probe).Handle;
                var before = Composed(ph);
                System.Windows.Interop.HwndSource.FromHwnd(ph).AddHook((IntPtr h, int msg, IntPtr wp, IntPtr lp, ref bool handled) => { if (msg == 0x85) handled = true; return IntPtr.Zero; });
                SendMessage(ph, 0x85, (IntPtr)1, IntPtr.Zero);
                probe.Width = 320;
                await Task.Delay(500);
                File.AppendAllText(log, "info probe composed before=" + before + " after=" + Composed(ph) + "\n");
                probe.Close();
                var ql = new PreviewWindow(w.Items.First());
                ql.Show();
                ql.Activate();
                await Task.Delay(800);
                Shot(ql, Path.Combine(outDir, "quicklook.png"));
                ql.Close();

                Check("drive argument", DefaultManager.FromArgument("C:\"") == "C:\\" && DefaultManager.FromArgument("D:") == "D:\\");
                DefaultManager.Enable();
                Check("default on", DefaultManager.Enabled);
                var me = System.Diagnostics.Process.GetCurrentProcess();
                // вместе с настройкой запускается фоновый процесс корзины: в счёт идут только новые окна
                await Task.Delay(1500);
                var running = System.Diagnostics.Process.GetProcessesByName(me.ProcessName).Select(p => p.Id).ToList();
                System.Diagnostics.Process.Start(new System.Diagnostics.ProcessStartInfo(Path.Combine(root, "Проекты")) { UseShellExecute = true });
                await Task.Delay(5000);
                var others = System.Diagnostics.Process.GetProcessesByName(me.ProcessName).Where(p => !running.Contains(p.Id)).ToList();
                Check("folder opens in this program", others.Count == 1 && others[0].MainWindowTitle.Length >= 0);
                foreach (var p in others) p.Kill();
                File.Copy(Path.Combine(root, "Архив", "Проекты.zip"), Path.Combine(root, "Архив", "снаружи.zip"));
                Directory.Delete(Path.Combine(root, "Архив", "Проекты"), true);
                System.Diagnostics.Process.Start(new System.Diagnostics.ProcessStartInfo(Path.Combine(root, "Архив", "снаружи.zip")) { UseShellExecute = true });
                await Task.Delay(6000);
                Check("zip opened from outside is unpacked by us", Directory.Exists(Path.Combine(root, "Архив", "Проекты")));
                foreach (var p in System.Diagnostics.Process.GetProcessesByName(me.ProcessName).Where(p => p.Id != me.Id)) p.Kill();
                DefaultManager.Disable();
                Check("default off", !DefaultManager.Enabled);
                // меню рабочего стола: настоящая правая кнопка по пустому месту и по значку
                {
                    var d_shellApp = Activator.CreateInstance(Type.GetTypeFromProgID("Shell.Application"));
                    d_shellApp.GetType().InvokeMember("MinimizeAll", System.Reflection.BindingFlags.InvokeMethod, null, d_shellApp, null);
                    await Task.Delay(1500);
                    var d_testFile = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory), "проверка.txt");
                    File.WriteAllText(d_testFile, "x");
                    DesktopAgent.Start(Application.Current.Dispatcher);
                    await Task.Delay(1500);
                    var d_anchorWindow = MenuProbe.FindWindow(null, DesktopAgent.MenuTitle);
                    var d_barTitles = MenuProbe.Titles(d_anchorWindow);
                    Check("desktop menu bar " + d_barTitles, d_barTitles == "Файл,Правка,Вид,Переход,Окно,Справка");
                    var d_area = System.Windows.Forms.Screen.PrimaryScreen.WorkingArea;
                    void Shoot(string name)
                    {
                        using var bitmap = new System.Drawing.Bitmap(d_area.Width, d_area.Height);
                        using (var g = System.Drawing.Graphics.FromImage(bitmap)) g.CopyFromScreen(0, 0, 0, 0, bitmap.Size);
                        bitmap.Save(Path.Combine(outDir, name + ".png"), System.Drawing.Imaging.ImageFormat.Png);
                    }
                    async Task Right(int x, int y)
                    {
                        MenuProbe.SetCursorPos(x, y); await Task.Delay(200);
                        MenuProbe.mouse_event(8, 0, 0, 0, IntPtr.Zero); await Task.Delay(100);
                        MenuProbe.mouse_event(16, 0, 0, 0, IntPtr.Zero); await Task.Delay(900);
                    }
                    await Right(d_area.Width / 2, d_area.Height / 3);
                    Check("right click on the desktop opens our menu", MenuWindow.Windows.Count == 1);
                    Shoot("desktop-menu");
                    if (MenuWindow.Windows.Count > 0)
                    {
                        // навести на «Сортировать по»: открывается вложенное меню
                        var d_menu = MenuWindow.Windows[0];
                        var d_panel = ((MenuWindow)d_menu).Rows;
                        var d_row = (FrameworkElement)d_panel[8];
                        var d_at = d_row.PointToScreen(new Point(40, d_row.ActualHeight / 2));
                        MenuProbe.SetCursorPos((int)d_at.X, (int)d_at.Y); MenuProbe.mouse_event(1, 1, 0, 0, IntPtr.Zero);
                        await Task.Delay(700);
                        Check("submenu opens on hover", MenuWindow.Windows.Count == 2);
                        Shoot("desktop-submenu");
                    }
                    MenuProbe.keybd_event(0x1B, 0, 0, IntPtr.Zero); MenuProbe.keybd_event(0x1B, 0, 2, IntPtr.Zero);
                    await Task.Delay(700);
                    Check("escape closes the menu", !MenuWindow.IsOpen);
                    var d_spot = MenuProbe.IconPoint("проверка");
                    Check("desktop icon is found " + d_spot, d_spot != null);
                    if (d_spot != null)
                    {
                        await Right(d_spot.Value.X, d_spot.Value.Y);
                        var d_texts = MenuWindow.Windows.Count == 1 ? MenuProbe.Texts(MenuWindow.Windows[0]) : "";
                        Check("right click on an icon opens the file menu: " + d_texts, d_texts.Contains("Переместить в Корзину") && d_texts.Contains("Дублировать"));
                        await Task.Delay(600);
                        Shoot("desktop-file-menu");
                        // щелчок мимо закрывает
                        MenuProbe.SetCursorPos(d_area.Width - 40, d_area.Height / 2); await Task.Delay(100);
                        MenuProbe.mouse_event(2, 0, 0, 0, IntPtr.Zero); MenuProbe.mouse_event(4, 0, 0, 0, IntPtr.Zero);
                        await Task.Delay(700);
                        Check("click outside closes the menu", !MenuWindow.IsOpen);
                    }
                    // пока программа занята, щелчок всё равно не должен уходить к Windows
                    {
                        MenuProbe.SetCursorPos(d_area.Width / 2, d_area.Height / 3); await Task.Delay(200);
                        var d_click = new System.Threading.Thread(() =>
                        {
                            System.Threading.Thread.Sleep(300);
                            MenuProbe.mouse_event(8, 0, 0, 0, IntPtr.Zero); System.Threading.Thread.Sleep(80);
                            MenuProbe.mouse_event(16, 0, 0, 0, IntPtr.Zero);
                        });
                        d_click.Start();
                        System.Threading.Thread.Sleep(2500);   // основной поток занят
                        await Task.Delay(900);
                        Check("right click is caught while the program is busy", MenuWindow.Windows.Count == 1 && MenuProbe.FindWindow("#32768", null) == IntPtr.Zero);
                        MenuWindow.CloseAll(false);
                        await Task.Delay(400);
                    }
                    // центр уведомлений: своя база того же вида, что у Windows
                    {
                        var d_dbPath = Path.Combine(root, "wpn.db");
                        Notifications.sqlite3_open_v2(Notifications.Utf(d_dbPath), out var d_db, 6, IntPtr.Zero);
                        void Sql(string sql) { Notifications.sqlite3_prepare_v2(d_db, Notifications.Utf(sql), -1, out var q, IntPtr.Zero); Notifications.sqlite3_step(q); Notifications.sqlite3_finalize(q); }
                        Sql("create table NotificationHandler(RecordId integer primary key, PrimaryId text)");
                        Sql("create table Notification(Id integer primary key, HandlerId integer, Type text, Payload blob, ArrivalTime integer)");
                        Sql("insert into NotificationHandler values(1,'Microsoft.ScreenSketch_8wekyb3d8bbwe!App'),(2,'Claude')");
                        var d_now = DateTime.Now.ToFileTime();
                        Sql("insert into Notification values(1,1,'toast','<toast><visual><binding><text>Снимок экрана скопирован в буфер обмена</text><text>Автоматически сохраняется в папке снимков</text></binding></visual></toast>'," + d_now + ")");
                        Sql("insert into Notification values(2,2,'toast','<toast><visual><binding><text>Claude</text><text>Ответ готов</text></binding></visual></toast>'," + (d_now - 36000000000L) + ")");
                        Notifications.sqlite3_close(d_db);
                        Notifications.Database = d_dbPath;
                        Notifications.HiddenFile = Path.Combine(root, "hidden.txt");
                        var d_notes = Notifications.Read();
                        Check("notifications are read " + d_notes.Count, d_notes.Count == 2 && d_notes[0].Title.StartsWith("Снимок"));
                        // погода для снимка подставная: сеть в проверке не нужна
                        Weather.Offline = true;
                        Weather.Latest = new Forecast { City = "Москва", Taken = DateTime.Now, Degrees = -4, Code = 71, Day = true,
                            Hours = Enumerable.Range(1, 6).Select(i => new Hour { At = DateTime.Today.AddHours(12 + i), Degrees = -4 - i / 2, Code = new[] { 71, 71, 3, 2, 0, 61 }[i - 1], Chance = i < 3 ? 40 : 0, Day = i < 4 }).ToList() };
                        var d_night = new byte[41]; d_night[18] = 0x13;
                        var d_lit = Toggles.Turned(d_night, true);
                        Check("night light record turns on and off", d_lit != null && d_lit.Length == 43 && d_lit[18] == 0x15 && d_lit[23] == 0x10 && Toggles.Turned(d_lit, false).Length == 41);
                        Check("the dock is recognised under its copy name too", DesktopAgent.BarOwners.Length > 0 && new[] { "Dock_64", "Dock_64.catalina" }.All(n => DesktopAgent.IsBarOwner(n) || DesktopAgent.BarOwners[0] != "Dock_64") && !DesktopAgent.IsBarOwner("explorer"));
                        // вместо Claude — окно Chrome: чужой процесс, рисует себя так же
                        var d_chrome = new[] { Environment.GetEnvironmentVariable("ProgramFiles"), Environment.GetEnvironmentVariable("ProgramFiles(x86)") }
                            .Select(p => Path.Combine(p ?? "", @"Google\Chrome\Application\chrome.exe")).FirstOrDefault(File.Exists);
                        Check("chrome is there to stand in for claude", d_chrome != null);
                        if (d_chrome != null)
                        {
                            var d_profile = Path.Combine(Path.GetTempPath(), "chrome-stand-in");
                            var d_process = System.Diagnostics.Process.Start(d_chrome, "--user-data-dir=\"" + d_profile + "\" --no-first-run --no-default-browser-check --new-window \"data:text/html,<title>stand-in</title><body style='background:%23ffe0a0'>Claude</body>\" --window-size=900,560 --window-position=60,60");
                            await Task.Delay(5000);
                            var d_handle = IntPtr.Zero;
                            ClaudeChrome.Match = h =>
                            {
                                var title = new System.Text.StringBuilder(200);
                                ClaudeChrome.GetWindowText(h, title, 200);
                                if (!title.ToString().StartsWith("stand-in")) return false;
                                d_handle = h;
                                return true;
                            };
                            await Task.Delay(3000);
                            Shoot("chrome-before");
                            ClaudeChrome.Start();
                            await Task.Delay(2000);
                            Check("claude window gets traffic lights inside it " + d_handle, ClaudeChrome.Left != null && ClaudeChrome.Menu != null);
                            Shoot("claude-chrome");
                            // красный кружок должен быть виден поверх того, что рисует сам Chrome
                            File.AppendAllText(log, "note claude stand-in: " + ClaudeChrome.Describe() + "\n");
                            var d_red = ClaudeChrome.Probe();
                            Check("the red light is visible on screen " + d_red.ToString("X6"), d_red == 0xFF5F57);
                            await Task.Delay(3000);
                            Shoot("claude-chrome-later");
                            ClaudeChrome.Stop();
                            foreach (var p in System.Diagnostics.Process.GetProcessesByName("chrome")) try { p.Kill(); } catch (Exception) { }
                        }
                        var d_native = System.Diagnostics.Process.Start("charmap.exe");
                        for (int i = 0; i < 40 && d_native.MainWindowHandle == IntPtr.Zero; i++) { await Task.Delay(250); d_native.Refresh(); }
                        var d_window = d_native.MainWindowHandle;
                        TitleBars.Only = h => h == d_window;
                        TitleBars.Start();
                        for (int i = 0; i < 40 && !TitleBars.Has(d_window); i++) await Task.Delay(250);
                        await Task.Delay(500);
                        Check("an ordinary window gets the Catalina title bar " + d_window + " " + TitleBars.Count, TitleBars.Has(d_window));
                        Shoot("title-bar");
                        TitleBars.Stop();
                        try { d_native.Kill(); } catch (Exception) { }
                        var corner = Shadow.CornerAlpha();
                        Check("no dark dots on the shadow corner " + corner, corner.bend <= corner.beside + 40);
                        NotificationPanel.Toggle(30);
                        await Task.Delay(1500);
                        Check("notification panel opens", NotificationPanel.IsOpen);
                        Check("notification panel slides over several frames " + NotificationPanel.LastSlideFrames, NotificationPanel.LastSlideFrames >= 7);
                        Shoot("notifications");
                        Notifications.Hide(d_notes.Take(1));
                        Check("removed notification stays removed", Notifications.Read().Count == 1);
                        var d_tabs = (System.Windows.Controls.Grid)((System.Windows.Controls.DockPanel)((System.Windows.Controls.Border)((System.Windows.Controls.Border)NotificationPanel.Current.Content).Child).Child).Children[0];
                        var d_today = (FrameworkElement)d_tabs.Children[0];
                        var d_at = d_today.PointToScreen(new Point(d_today.ActualWidth / 2, d_today.ActualHeight / 2));
                        MenuProbe.SetCursorPos((int)d_at.X, (int)d_at.Y); await Task.Delay(200);
                        MenuProbe.mouse_event(2, 0, 0, 0, IntPtr.Zero); MenuProbe.mouse_event(4, 0, 0, 0, IntPtr.Zero);
                        await Task.Delay(800);
                        Shoot("notifications-today");
                        Check("click inside keeps the panel", NotificationPanel.IsOpen);
                        MenuProbe.keybd_event(0x1B, 0, 0, IntPtr.Zero); MenuProbe.keybd_event(0x1B, 0, 2, IntPtr.Zero);
                        await Task.Delay(900);
                        Check("escape closes the panel", !NotificationPanel.IsOpen);
                    }
                    // панель Windows, открытая мимо нас, сменяется нашей
                    Check("windows notification panel is recognised", DesktopAgent.IsWindowsPanel("Windows.UI.Core.CoreWindow", "Центр уведомлений", "ShellExperienceHost")
                        && !DesktopAgent.IsWindowsPanel("Windows.UI.Core.CoreWindow", "Поиск", "SearchHost"));
                    DesktopAgent.End();
                    File.Delete(d_testFile);
                }
            }
            catch (Exception ex) { failed++; File.AppendAllText(log, "CRASH " + ex + "\n"); }
            File.AppendAllText(log, "failed=" + failed + "\n");
            Environment.Exit(failed == 0 ? 0 : 1);
        }

        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern IntPtr GetMenu(IntPtr h);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern bool DrawMenuBar(IntPtr h);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern int GetMenuItemCount(IntPtr m);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern IntPtr GetSubMenu(IntPtr m, int pos);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern int GetMenuItemID(IntPtr m, int pos);
        [System.Runtime.InteropServices.DllImport("user32.dll", CharSet = System.Runtime.InteropServices.CharSet.Unicode)] static extern int GetMenuString(IntPtr m, int item, System.Text.StringBuilder s, int max, int flags);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern IntPtr SendMessage(IntPtr h, int msg, IntPtr w, IntPtr l);

        [System.Runtime.InteropServices.DllImport("dwmapi.dll")] static extern int DwmGetWindowAttribute(IntPtr h, int attr, out int value, int size);
        static bool Composed(IntPtr h) => DwmGetWindowAttribute(h, 1, out var on, 4) == 0 && on != 0;

        internal static void Shot(Window w, string path)
        {
            var root = (FrameworkElement)w.Content;
            int width = (int)Math.Ceiling(root.ActualWidth), height = (int)Math.Ceiling(root.ActualHeight);
            var visual = new DrawingVisual();
            using (var dc = visual.RenderOpen())
            {
                dc.DrawRectangle(Brushes.Gainsboro, null, new Rect(0, 0, width, height));
                dc.DrawRectangle(new VisualBrush(root), null, new Rect(0, 0, width, height));
            }
            var bmp = new RenderTargetBitmap(width * 2, height * 2, 192, 192, PixelFormats.Pbgra32);
            bmp.Render(visual);
            var enc = new PngBitmapEncoder();
            enc.Frames.Add(BitmapFrame.Create(bmp));
            using var s = File.Create(path);
            enc.Save(s);
        }
    }
    static class MenuProbe
    {
        [System.Runtime.InteropServices.DllImport("user32.dll", CharSet = System.Runtime.InteropServices.CharSet.Unicode)] public static extern IntPtr FindWindow(string cls, string title);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern IntPtr GetMenu(IntPtr h);
        [System.Runtime.InteropServices.DllImport("user32.dll")] static extern int GetMenuItemCount(IntPtr m);
        [System.Runtime.InteropServices.DllImport("user32.dll", CharSet = System.Runtime.InteropServices.CharSet.Unicode)] static extern int GetMenuString(IntPtr m, int item, System.Text.StringBuilder s, int max, int flags);
        [System.Runtime.InteropServices.DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
        [System.Runtime.InteropServices.DllImport("user32.dll")] public static extern void mouse_event(uint flags, int dx, int dy, uint data, IntPtr extra);
        [System.Runtime.InteropServices.DllImport("user32.dll")] public static extern void keybd_event(byte key, byte scan, uint flags, IntPtr extra);
        public static string Titles(IntPtr window)
        {
            var bar = GetMenu(window);
            var list = new System.Collections.Generic.List<string>();
            for (int i = 0; i < GetMenuItemCount(bar); i++) { var s = new System.Text.StringBuilder(64); GetMenuString(bar, i, s, 64, 0x400); list.Add(s.ToString()); }
            return string.Join(",", list);
        }
        public static string Texts(System.Windows.Window menu) => string.Join("|", ((MenuWindow)menu).Rows.OfType<System.Windows.Controls.Border>()
            .Select(b => b.Child).OfType<System.Windows.Controls.Grid>().Select(g => ((System.Windows.Controls.TextBlock)g.Children[1]).Text));
        /// <summary>Середина значка рабочего стола по имени — через средства доступности.</summary>
        public static System.Drawing.Point? IconPoint(string name)
        {
            var root = System.Windows.Automation.AutomationElement.RootElement;
            var desktop = root.FindFirst(System.Windows.Automation.TreeScope.Children, new System.Windows.Automation.PropertyCondition(System.Windows.Automation.AutomationElement.ClassNameProperty, "Progman"));
            if (desktop == null) return null;
            foreach (System.Windows.Automation.AutomationElement item in desktop.FindAll(System.Windows.Automation.TreeScope.Descendants, new System.Windows.Automation.PropertyCondition(System.Windows.Automation.AutomationElement.ControlTypeProperty, System.Windows.Automation.ControlType.ListItem)))
                if (item.Current.Name.StartsWith(name))
                {
                    var r = item.Current.BoundingRectangle;
                    return new System.Drawing.Point((int)(r.X + r.Width / 2), (int)(r.Y + r.Height / 3));
                }
            return null;
        }
    }
    static class ShadowProbe
    {
        [System.Runtime.InteropServices.DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr h);
        [System.Runtime.InteropServices.DllImport("user32.dll")] public static extern int GetWindowLong(IntPtr h, int index);
        [System.Runtime.InteropServices.DllImport("user32.dll")] public static extern int SetWindowLong(IntPtr h, int index, int value);
        [System.Runtime.InteropServices.DllImport("user32.dll")] public static extern bool SetLayeredWindowAttributes(IntPtr h, uint key, byte alpha, uint flags);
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
