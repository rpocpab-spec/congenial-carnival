using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Interop;
using System.Windows.Threading;
using Microsoft.Win32;

namespace MacExplorer
{
    /// <summary>
    /// Рабочий стол как в Finder. Фоновый процесс делает две вещи:
    /// по правой кнопке на рабочем столе показывает меню Catalina вместо меню Windows (с Shift — прежнее)
    /// и держит скрытое окно с обычным меню «Файл … Справка», которое MyDockFinder показывает вверху.
    /// </summary>
    static class DesktopAgent
    {
        const string Run = @"Software\Microsoft\Windows\CurrentVersion\Run", Value = "MacExplorerDesktop", Settings = @"Software\MacExplorer";
        const string StopName = "MacExplorer.Desktop.Stop", OneName = "MacExplorer.Desktop.One";
        internal const string MenuTitle = "MacFinderDesktopMenu";
        const string BinName = "::{645FF040-5081-101B-9F08-00AA002F954E}";

        [StructLayout(LayoutKind.Sequential)] struct POINT { public int X, Y; }
        [StructLayout(LayoutKind.Sequential)] struct MOUSE { public POINT Point; public uint Data, Flags, Time; public IntPtr Extra; }
        delegate IntPtr Hook(int code, IntPtr wParam, IntPtr lParam);
        [DllImport("user32.dll")] static extern IntPtr SetWindowsHookEx(int id, Hook proc, IntPtr module, uint thread);
        [DllImport("user32.dll")] static extern bool UnhookWindowsHookEx(IntPtr hook);
        [DllImport("user32.dll")] static extern IntPtr CallNextHookEx(IntPtr hook, int code, IntPtr wParam, IntPtr lParam);
        [DllImport("kernel32.dll", CharSet = CharSet.Unicode)] static extern IntPtr GetModuleHandle(string name);
        [DllImport("user32.dll")] static extern IntPtr WindowFromPoint(POINT p);
        [DllImport("user32.dll")] static extern IntPtr GetAncestor(IntPtr h, int flags);
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int max);
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern IntPtr FindWindowEx(IntPtr parent, IntPtr after, string cls, string title);
        [DllImport("user32.dll")] static extern bool ScreenToClient(IntPtr h, ref POINT p);
        [DllImport("user32.dll")] static extern short GetAsyncKeyState(int key);
        [DllImport("user32.dll")] static extern bool SetForegroundWindow(IntPtr h);
        [DllImport("user32.dll")] static extern void keybd_event(byte key, byte scan, uint flags, IntPtr extra);
        [DllImport("user32.dll")] static extern IntPtr SendMessageTimeout(IntPtr h, int msg, IntPtr w, IntPtr l, int flags, int timeout, out IntPtr result);
        [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
        [DllImport("user32.dll")] static extern IntPtr CreateMenu();
        [DllImport("user32.dll")] static extern IntPtr CreatePopupMenu();
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern bool AppendMenu(IntPtr menu, int flags, IntPtr id, string text);
        [DllImport("user32.dll")] static extern bool SetMenu(IntPtr hwnd, IntPtr menu);
        [DllImport("kernel32.dll")] static extern IntPtr OpenProcess(int access, bool inherit, uint pid);
        [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr h);
        [DllImport("kernel32.dll")] static extern IntPtr VirtualAllocEx(IntPtr process, IntPtr at, IntPtr size, int type, int protect);
        [DllImport("kernel32.dll")] static extern bool VirtualFreeEx(IntPtr process, IntPtr at, IntPtr size, int type);
        [DllImport("kernel32.dll")] static extern bool WriteProcessMemory(IntPtr process, IntPtr at, byte[] data, IntPtr size, IntPtr written);

        static string Exe => Assembly.GetExecutingAssembly().Location;
        static string DesktopDir => Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory);

        public static bool Enabled
        {
            get { using var k = Registry.CurrentUser.OpenSubKey(Run); return k?.GetValue(Value) != null; }
        }

        public static void Enable()
        {
            using (var k = Registry.CurrentUser.CreateSubKey(Run)) k.SetValue(Value, "\"" + Exe + "\" --desktop-agent");
            using (var k = Registry.CurrentUser.CreateSubKey(Settings)) k.SetValue("DesktopMenuAsked", 1);
            Stop();
            Process.Start(new ProcessStartInfo(Exe, "--desktop-agent") { UseShellExecute = false });
        }

        public static void Disable()
        {
            using (var k = Registry.CurrentUser.OpenSubKey(Run, true)) k?.DeleteValue(Value, false);
            using (var k = Registry.CurrentUser.CreateSubKey(Settings)) k.SetValue("DesktopMenuAsked", 1);
            Stop();
        }

        static void Stop()
        {
            if (EventWaitHandle.TryOpenExisting(StopName, out var stop)) { stop.Set(); stop.Dispose(); }
        }

        /// <summary>При первом запуске включается само, дальше — как выбрал пользователь; работающий процесс сменяется новым.</summary>
        public static void Repair()
        {
            try
            {
                using var k = Registry.CurrentUser.CreateSubKey(Settings);
                if (Enabled || k.GetValue("DesktopMenuAsked") == null) Enable();
            }
            catch { }
        }

        static Mutex one;
        static Window anchor;
        static IntPtr mouse, keys;
        static Hook mouseProc, keyProc;
        static bool swallowUp, swallowLeft, swallowRight;
        static readonly List<Action> commands = new List<Action>();

        public static void Agent(Application app)
        {
            app.ShutdownMode = ShutdownMode.OnExplicitShutdown;
            one = new Mutex(false, OneName);
            try { if (!one.WaitOne(10000)) { app.Shutdown(); return; } }
            catch (AbandonedMutexException) { }
            var stop = new EventWaitHandle(false, EventResetMode.ManualReset, StopName);
            stop.Reset();
            Start(app.Dispatcher);
            ThreadPool.RegisterWaitForSingleObject(stop, (o, t) => app.Dispatcher.BeginInvoke(new Action(() => { End(); app.Shutdown(); })), null, -1, true);
        }

        internal static void Start(Dispatcher ui)
        {
            anchor = new Window { Title = MenuTitle, ShowInTaskbar = false, Width = 200, Height = 80 };
            var h = new WindowInteropHelper(anchor).EnsureHandle();
            BuildMenu(h);
            HwndSource.FromHwnd(h).AddHook((IntPtr w, int msg, IntPtr wp, IntPtr lp, ref bool handled) =>
            {
                if (msg == 0x0111 && lp == IntPtr.Zero)
                {
                    int n = (int)(wp.ToInt64() & 0xFFFF) - 0x200;
                    if (n >= 0 && n < commands.Count) { handled = true; ui.BeginInvoke(new Action(() => Safely(commands[n]))); }
                }
                return IntPtr.Zero;
            });
            mouseProc = OnMouse;
            keyProc = OnKey;
            // Перехватчики — в отдельном потоке: пока основной занят меню или панелью, Windows перестаёт их ждать
            // и пропускает щелчок дальше (открывались меню и уведомления самой Windows)
            var ready = new ManualResetEventSlim();
            var thread = new Thread(() =>
            {
                hooks = Dispatcher.CurrentDispatcher;
                mouse = SetWindowsHookEx(14, mouseProc, GetModuleHandle(null), 0);
                keys = SetWindowsHookEx(13, keyProc, GetModuleHandle(null), 0);
                ready.Set();
                Dispatcher.Run();
            }) { IsBackground = true, Priority = System.Threading.ThreadPriority.Highest };
            thread.SetApartmentState(ApartmentState.STA);
            thread.Start();
            ready.Wait();
            ui.BeginInvoke(DispatcherPriority.ApplicationIdle, new Action(() => Safely(NotificationPanel.Prepare)));
            watchProc = (hook, type, window, obj, child, thread, time) => ui.BeginInvoke(new Action(() => Safely(() => Foreground(window))));
            watch = SetWinEventHook(3, 3, IntPtr.Zero, watchProc, 0, 0, 0);
            Note("start");
            ClaudeChrome.Start();
            TitleBars.Start();
        }

        static Dispatcher hooks;

        internal static void End()
        {
            ClaudeChrome.Stop();
            TitleBars.Stop();
            hooks?.InvokeShutdown();
            UnhookWindowsHookEx(mouse);
            UnhookWindowsHookEx(keys);
            UnhookWinEvent(watch);
            MenuWindow.CloseAll(false);
            NotificationPanel.Dismiss();
            anchor?.Close();
        }

        static void Safely(Action a)
        {
            try { a(); }
            catch (Exception e) { MessageBox.Show(e.InnerException?.Message ?? e.Message, "Finder"); }
        }

        static string ClassOf(IntPtr h)
        {
            var s = new StringBuilder(64);
            GetClassName(h, s, s.Capacity);
            return s.ToString();
        }

        static bool OverDesktop(POINT p)
        {
            var h = WindowFromPoint(p);
            var root = ClassOf(GetAncestor(h, 2));
            if (root != "Progman" && root != "WorkerW") return false;
            var cls = ClassOf(h);
            return cls == "SysListView32" || cls == "SHELLDLL_DefView" || cls == "WorkerW" || cls == "Progman";
        }

        [StructLayout(LayoutKind.Sequential)] struct RECT { public int Left, Top, Right, Bottom; }
        [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);
        [DllImport("user32.dll")] static extern int GetSystemMetrics(int index);
        [DllImport("user32.dll")] static extern uint GetDpiForSystem();
        [DllImport("user32.dll")] static extern IntPtr GetForegroundWindow();
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder s, int max);
        delegate void WinEvent(IntPtr hook, uint type, IntPtr hwnd, int obj, int child, uint thread, uint time);
        [DllImport("user32.dll")] static extern IntPtr SetWinEventHook(uint from, uint to, IntPtr module, WinEvent proc, uint pid, uint thread, uint flags);
        [DllImport("user32.dll")] static extern bool UnhookWinEvent(IntPtr hook);

        static string TitleOf(IntPtr h) { var s = new StringBuilder(128); GetWindowText(h, s, s.Capacity); return s.ToString(); }

        [DllImport("kernel32.dll", CharSet = CharSet.Unicode)] static extern bool QueryFullProcessImageName(IntPtr process, int flags, StringBuilder name, ref int size);
        [DllImport("kernel32.dll", EntryPoint = "CloseHandle")] static extern bool CloseProcess(IntPtr handle);
        [DllImport("kernel32.dll", EntryPoint = "OpenProcess")] static extern IntPtr QueryProcess(int access, bool inherit, uint id);
        [DllImport("user32.dll", EntryPoint = "SystemParametersInfoW")] static extern bool WorkArea(int action, int param, out RECT r, int flags);

        static string ProcessOf(IntPtr h)
        {
            GetWindowThreadProcessId(h, out var pid);
            var process = QueryProcess(0x1000, false, pid);   // только спросить имя
            if (process == IntPtr.Zero) return "";
            var name = new StringBuilder(520);
            int size = name.Capacity;
            var ok = QueryFullProcessImageName(process, 0, name, ref size);
            CloseProcess(process);
            return ok ? Path.GetFileNameWithoutExtension(name.ToString()) : "";
        }

        static int BarHeight(double scale)
        {
            int top = WorkArea(0x30, 0, out var area, 0) ? area.Top : 0;
            return top > 0 && top <= 80 ? top : (int)Math.Round(30 * scale);
        }

        /// <summary>Короткий журнал рядом с программой: по нему видно, куда щёлкнули и что открылось.</summary>
        static void Note(string line)
        {
            try
            {
                var file = Path.Combine(Path.GetDirectoryName(Exe), "desktop-agent.log");
                if (File.Exists(file) && new FileInfo(file).Length > 60000) File.Delete(file);
                lock (noteLock) File.AppendAllText(file, DateTime.Now.ToString("HH:mm:ss ") + line + Environment.NewLine);
            }
            catch (Exception) { }
        }

        static readonly object noteLock = new object();
        internal static bool IsWindowsPanel(string cls, string title, string process) =>
            cls == "Windows.UI.Core.CoreWindow" && (process == "ShellExperienceHost" || process == "ShellHost") &&
            (title.IndexOf("Центр уведомлений", StringComparison.OrdinalIgnoreCase) >= 0 || title.IndexOf("Notification Center", StringComparison.OrdinalIgnoreCase) >= 0);

        static IntPtr watch;
        static WinEvent watchProc;
        static DateTime dismissed;
        static bool passEsc;

        /// <summary>Панель Windows всё же открылась (часами, Win+N или щелчок прошёл мимо нас): закрыть её и показать нашу.</summary>
        static async void Foreground(IntPtr h)
        {
            var cls = ClassOf(h);
            var process = ProcessOf(h);
            var title = TitleOf(h);
            if (process.StartsWith("Shell", StringComparison.OrdinalIgnoreCase) || process.StartsWith("Dock", StringComparison.OrdinalIgnoreCase))
                Note($"front {cls} «{title}» {process}");
            if (!IsWindowsPanel(cls, title, process)) return;
            // во время своей анимации панель Windows Esc не слышит — повторяем, пока не уйдёт
            for (int attempt = 0; attempt < 6 && GetForegroundWindow() == h; attempt++)
            {
                passEsc = true;
                keybd_event(0x1B, 0, 0, IntPtr.Zero);
                keybd_event(0x1B, 0, 2, IntPtr.Zero);
                await Task.Delay(120);
                passEsc = false;
            }
            // только что закрыли нашу этим же щелчком — заново не открывать
            if (!NotificationPanel.IsOpen && DateTime.Now - dismissed > TimeSpan.FromMilliseconds(800))
                NotificationPanel.Toggle(BarHeight(Math.Max(1.0, GetDpiForSystem() / 96.0)));
        }
        /// <summary>Чья строка меню вверху экрана (для проверки подменяется).</summary>
        internal static string[] BarOwners = { "Dock_64", "Dock_32", "Mydock", "dock" };

        // док могли запустить и прямо из копии (Dock_64.catalina.exe) — это тот же док
        internal static bool IsBarOwner(string process) => BarOwners.Any(o =>
            process.Equals(o, StringComparison.OrdinalIgnoreCase) || process.StartsWith(o + ".", StringComparison.OrdinalIgnoreCase));

        /// <summary>Щелчок по значку списка (крайний справа в строке меню) или по часам.</summary>
        static bool OverListIcon(POINT p, out int barHeight)
        {
            barHeight = 0;
            if (p.Y < 0 || p.Y > 80) return false;
            var root = GetAncestor(WindowFromPoint(p), 2);
            var owner = ProcessOf(root);
            var scale = Math.Max(1.0, GetDpiForSystem() / 96.0);
            // строка меню занимает место над рабочей областью; значок списка — в самом правом углу
            barHeight = BarHeight(scale);
            var fromRight = (GetSystemMetrics(0) - p.X) / scale;
            // часы стоят левее лупы: «Пн 9:20 AM»
            bool hit = p.Y < barHeight && (fromRight <= 48 || fromRight > 95 && fromRight <= 200) && IsBarOwner(owner);
            GetWindowRect(root, out var r);
            Note($"click {p.X},{p.Y} {ClassOf(root)} «{TitleOf(root)}» {owner} {r.Left},{r.Top},{r.Right},{r.Bottom} bar={barHeight} scale={scale} hit={hit}");
            return hit;
        }

        static bool Held(int key) => (GetAsyncKeyState(key) & 0x8000) != 0;

        static IntPtr OnMouse(int code, IntPtr wParam, IntPtr lParam)
        {
            if (code >= 0)
            {
                int msg = (int)wParam;
                if (msg == 0x0201 || msg == 0x0204 || msg == 0x0207)
                {
                    var m = (MOUSE)Marshal.PtrToStructure(lParam, typeof(MOUSE));
                    // значок списка в правом углу строки меню MyDockFinder открывает наш центр уведомлений
                    // и по часам тоже: иначе MyDockFinder открывает поверх нашей панели панель Windows
                    if ((msg == 0x0201 || msg == 0x0204) && OverListIcon(m.Point, out int bar))
                    {
                        if (msg == 0x0201) swallowLeft = true; else swallowRight = true;
                        Application.Current.Dispatcher.BeginInvoke(new Action(() => Safely(() => NotificationPanel.Toggle(bar))));
                        return (IntPtr)1;
                    }
                    if (NotificationPanel.IsOpen && !NotificationPanel.Contains(m.Point.X, m.Point.Y))
                    {
                        dismissed = DateTime.Now;
                        Application.Current.Dispatcher.BeginInvoke(new Action(NotificationPanel.Dismiss));
                    }
                    if (MenuWindow.IsOpen && !MenuWindow.Contains(m.Point.X, m.Point.Y))
                        Application.Current.Dispatcher.BeginInvoke(new Action(() => MenuWindow.CloseAll()));
                    // Shift, Ctrl и Alt оставляют обычное меню Windows
                    if (msg == 0x0204 && !MenuWindow.Contains(m.Point.X, m.Point.Y) && !Held(0x10) && !Held(0x11) && !Held(0x12) && OverDesktop(m.Point))
                    {
                        swallowUp = true;
                        return (IntPtr)1;
                    }
                }
                else if (msg == 0x0202 && swallowLeft) { swallowLeft = false; return (IntPtr)1; }
                else if (msg == 0x0205 && swallowRight) { swallowRight = false; return (IntPtr)1; }
                else if (msg == 0x0205 && swallowUp)
                {
                    swallowUp = false;
                    var m = (MOUSE)Marshal.PtrToStructure(lParam, typeof(MOUSE));
                    Application.Current.Dispatcher.BeginInvoke(new Action(() => Safely(() => ShowMenu(m.Point.X, m.Point.Y))));
                    return (IntPtr)1;
                }
            }
            return CallNextHookEx(mouse, code, wParam, lParam);
        }

        static IntPtr OnKey(int code, IntPtr wParam, IntPtr lParam)
        {
            if (code >= 0 && !passEsc && (MenuWindow.IsOpen || NotificationPanel.IsOpen) && Marshal.ReadInt32(lParam) == 0x1B)
            {
                if ((int)wParam == 0x0100) Application.Current.Dispatcher.BeginInvoke(new Action(() => { MenuWindow.CloseAll(); NotificationPanel.Dismiss(); }));
                return (IntPtr)1;
            }
            return CallNextHookEx(keys, code, wParam, lParam);
        }

        // ---------- значки рабочего стола ----------

        static IntPtr IconList()
        {
            IntPtr Under(IntPtr top)
            {
                var view = FindWindowEx(top, IntPtr.Zero, "SHELLDLL_DefView", null);
                return view == IntPtr.Zero ? IntPtr.Zero : FindWindowEx(view, IntPtr.Zero, "SysListView32", null);
            }
            var list = Under(FindWindowEx(IntPtr.Zero, IntPtr.Zero, "Progman", null));
            for (var w = IntPtr.Zero; list == IntPtr.Zero && (w = FindWindowEx(IntPtr.Zero, w, "WorkerW", null)) != IntPtr.Zero;) list = Under(w);
            return list;
        }

        static IntPtr Ask(IntPtr h, int msg, long w, IntPtr l)
        {
            SendMessageTimeout(h, msg, (IntPtr)w, l, 2, 500, out var result);
            return result;
        }

        /// <summary>Номер значка под точкой экрана или -1. Значок заодно выделяется, как в Finder.</summary>
        static int IconAt(int x, int y)
        {
            var list = IconList();
            var p = new POINT { X = x, Y = y };
            if (list == IntPtr.Zero || !ScreenToClient(list, ref p)) return -1;
            GetWindowThreadProcessId(list, out var pid);
            var process = OpenProcess(0x0008 | 0x0010 | 0x0020, false, pid);
            if (process == IntPtr.Zero) return -1;
            var memory = VirtualAllocEx(process, IntPtr.Zero, (IntPtr)128, 0x3000, 4);
            try
            {
                var data = new byte[128];
                BitConverter.GetBytes(p.X).CopyTo(data, 0);
                BitConverter.GetBytes(p.Y).CopyTo(data, 4);
                WriteProcessMemory(process, memory, data, (IntPtr)data.Length, IntPtr.Zero);
                int index = (int)Ask(list, 0x1012, 0, memory).ToInt64();   // LVM_HITTEST
                if (index < 0 || index >= (int)Ask(list, 0x1004, 0, IntPtr.Zero).ToInt64()) return -1;
                if (((long)Ask(list, 0x102C, index, (IntPtr)2) & 2) == 0)
                {
                    void State(long item, int state)
                    {
                        var lv = new byte[128];
                        BitConverter.GetBytes(state).CopyTo(lv, 12);
                        BitConverter.GetBytes(3).CopyTo(lv, 16);
                        WriteProcessMemory(process, memory, lv, (IntPtr)lv.Length, IntPtr.Zero);
                        Ask(list, 0x102B, item, memory);           // LVM_SETITEMSTATE
                    }
                    State(-1, 0);
                    State(index, 3);
                }
                return index;
            }
            finally
            {
                VirtualFreeEx(process, memory, IntPtr.Zero, 0x8000);
                CloseHandle(process);
            }
        }

        // ---------- оболочка: вид рабочего стола и выделенное ----------

        static object Call(object o, string name, BindingFlags kind, params object[] args) => o.GetType().InvokeMember(name, kind, null, o, args);
        static object Get(object o, string name) => Call(o, name, BindingFlags.GetProperty);
        static void Set(object o, string name, object value) => Call(o, name, BindingFlags.SetProperty, value);
        static object Invoke(object o, string name, params object[] args) => Call(o, name, BindingFlags.InvokeMethod, args);

        /// <summary>Окно рабочего стола глазами оболочки: его документ умеет менять вид и отдаёт выделенное.</summary>
        static object Shell()
        {
            var windows = Activator.CreateInstance(Type.GetTypeFromCLSID(new Guid("9BA05972-F6A8-11CF-A442-00A0C90A8F39")));
            var args = new object[] { 0, null, 8, 0, 1 };
            var byRef = new ParameterModifier(5);
            byRef[3] = true;
            return windows.GetType().InvokeMember("FindWindowSW", BindingFlags.InvokeMethod, null, windows, args, new[] { byRef }, null, null);
        }

        static object View() => Get(Shell(), "Document");

        static List<string> Selected()
        {
            var result = new List<string>();
            try
            {
                var items = Invoke(View(), "SelectedItems");
                int n = (int)Get(items, "Count");
                for (int i = 0; i < n; i++) result.Add((string)Get(Invoke(items, "Item", i), "Path"));
            }
            catch (Exception) { }
            return result;
        }

        static void TryView(Action<object> change)
        {
            try { change(View()); }
            catch (Exception) { }
        }

        static object Read(string name, object fallback)
        {
            try { return Get(View(), name); }
            catch (Exception) { return fallback; }
        }

        /// <summary>Сочетание клавиш самому рабочему столу.</summary>
        static void Keys(byte key)
        {
            keybd_event(0x12, 0, 0, IntPtr.Zero);
            keybd_event(0x12, 0, 2, IntPtr.Zero);
            var list = IconList();
            SetForegroundWindow(GetAncestor(list, 2));
            keybd_event(0x11, 0, 0, IntPtr.Zero);
            keybd_event(key, 0, 0, IntPtr.Zero);
            keybd_event(key, 0, 2, IntPtr.Zero);
            keybd_event(0x11, 0, 2, IntPtr.Zero);
        }

        // ---------- команды ----------

        static void Finder(string path) => Process.Start(new ProcessStartInfo(Exe, "\"" + path.TrimEnd('\\') + (path.EndsWith(":\\") ? "\\\\" : "") + "\"") { UseShellExecute = false });
        static void TrashWindow() => Process.Start(new ProcessStartInfo(Exe, "--trash") { UseShellExecute = false });
        static bool IsReal(string p) => File.Exists(p) || Directory.Exists(p);

        static void OpenItems(List<string> paths)
        {
            foreach (var p in paths)
            {
                if (p.Equals(BinName, StringComparison.OrdinalIgnoreCase)) TrashWindow();
                else if (Directory.Exists(p)) Finder(p);
                else Process.Start(new ProcessStartInfo(p.StartsWith("::") ? "explorer.exe" : p, p.StartsWith("::") ? "shell:" + p : "") { UseShellExecute = true });
            }
        }

        static void Info(List<string> paths)
        {
            var real = paths.Where(IsReal).ToList();
            var w = new InfoWindow(real.Count > 0 ? real : new List<string> { DesktopDir }, null);
            w.Show();
            w.Activate();
        }

        /// <summary>Выделяет значок и открывает поле переименования.</summary>
        static async void Edit(string path)
        {
            for (int i = 0; i < 12; i++)
            {
                await Task.Delay(150);
                var list = IconList();
                try
                {
                    var shell = View();
                    var folder = Get(shell, "Folder");
                    var item = Invoke(folder, "ParseName", Path.GetFileName(path));
                    if (item == null) continue;
                    keybd_event(0x12, 0, 0, IntPtr.Zero);
                    keybd_event(0x12, 0, 2, IntPtr.Zero);
                    SetForegroundWindow(GetAncestor(list, 2));
                    Invoke(shell, "SelectItem", item, 1 | 4 | 8 | 16);
                    Invoke(shell, "SelectItem", item, 3);
                    return;
                }
                catch (Exception) { }
            }
        }

        static void NewFolder() => Edit(FileOps.NewFolder(DesktopDir));

        static void MoveToTrash(List<string> paths) => FileOps.Trash(paths.Where(IsReal));

        static void Duplicate(List<string> paths)
        {
            foreach (var p in paths.Where(IsReal)) FileOps.Transfer(new[] { p }, Path.GetDirectoryName(p), false);
        }

        static void Sort(string property) => TryView(v => Set(v, "SortColumns", "prop:" + property + ";"));
        static void IconSize(int size) => TryView(v => Set(v, "IconSize", size));
        static int Flags() => Convert.ToInt32(Read("FolderFlags", 0));
        static void Toggle(int flag) => TryView(v => Set(v, "FolderFlags", Convert.ToInt32(Get(v, "FolderFlags")) ^ flag));

        /// <summary>«Убрать»: значки встают по порядку, дальше их снова можно двигать.</summary>
        static async void CleanUp()
        {
            int before = Flags();
            TryView(v => Set(v, "FolderFlags", before | 1 | 4));
            await Task.Delay(400);
            TryView(v => Set(v, "FolderFlags", before | 4));
        }

        static void Refresh() => TryView(_ => Invoke(Shell(), "Refresh"));
        static void Start(string what) => Process.Start(new ProcessStartInfo(what) { UseShellExecute = true });
        static void Windows(string method) => Invoke(Activator.CreateInstance(Type.GetTypeFromProgID("Shell.Application")), method);

        static void Help() => MessageBox.Show(
            "Правая кнопка на рабочем столе — меню Finder.\nShift + правая кнопка — прежнее меню Windows.\n\n" +
            "Двойной щелчок открывает, Delete переносит в Корзину, F2 переименовывает.", "Справка Finder");

        static List<MacItem> SortItems() => new List<MacItem>
        {
            new MacItem("Имя", () => Sort("System.ItemNameDisplay")),
            new MacItem("Тип", () => Sort("System.ItemTypeText")),
            new MacItem("Дата изменения", () => Sort("System.DateModified")),
            new MacItem("Размер", () => Sort("System.Size")),
        };

        static List<MacItem> ViewItems()
        {
            int size = Convert.ToInt32(Read("IconSize", 48)), flags = Flags();
            return new List<MacItem>
            {
                new MacItem("Крупные значки", () => IconSize(96)) { Checked = size >= 72 },
                new MacItem("Средние значки", () => IconSize(48)) { Checked = size >= 40 && size < 72 },
                new MacItem("Мелкие значки", () => IconSize(32)) { Checked = size < 40 },
                null,
                new MacItem("Выравнивать по сетке", () => Toggle(4)) { Checked = (flags & 4) != 0 },
                new MacItem("Упорядочивать автоматически", () => Toggle(1)) { Checked = (flags & 1) != 0 },
                new MacItem("Показывать значки", () => Toggle(0x1000)) { Checked = (flags & 0x1000) == 0 },
            };
        }

        internal static List<MacItem> DesktopItems() => new List<MacItem>
        {
            new MacItem("Новая папка", NewFolder),
            null,
            new MacItem("Свойства", () => Info(new List<string>())),
            new MacItem("Сменить обои рабочего стола…", () => Start("ms-settings:personalization-background")),
            null,
            new MacItem("Вставить объект", () => FileOps.Paste(DesktopDir, false)) { Enabled = Clipboard.ContainsFileDropList() },
            new MacItem("Отменить", () => Keys(0x5A)),
            null,
            new MacItem("Сортировать по") { Sub = SortItems() },
            new MacItem("Убрать", CleanUp),
            new MacItem("Параметры вида") { Sub = ViewItems() },
            new MacItem("Обновить", Refresh),
        };

        internal static List<MacItem> FileItems(List<string> paths)
        {
            if (paths.Count == 1 && paths[0].Equals(BinName, StringComparison.OrdinalIgnoreCase))
                return new List<MacItem>
                {
                    new MacItem("Открыть", TrashWindow),
                    null,
                    new MacItem("Очистить Корзину", () => { if (MessageBoxMac.Ask(null, "Очистить Корзину?", "Это действие нельзя отменить.", "Очистить Корзину")) Bin.Empty(); }),
                };
            var real = paths.Where(IsReal).ToList();
            var name = paths.Count == 1 ? "«" + Path.GetFileName(paths[0]) + "»" : "объекты: " + paths.Count;
            var items = new List<MacItem> { new MacItem("Открыть", () => OpenItems(paths)) };
            if (real.Count == 0) return items;
            items.AddRange(new[]
            {
                null,
                new MacItem("Переместить в Корзину", () => MoveToTrash(real)),
                null,
                new MacItem("Свойства", () => Info(real)),
                new MacItem("Переименовать", () => Edit(real[0])) { Enabled = real.Count == 1 },
                new MacItem("Сжать " + name, () => FileOps.Zip(real, DesktopDir)),
                new MacItem("Дублировать", () => Duplicate(real)),
                null,
                new MacItem("Вырезать", () => FileOps.ToClipboard(real, true)),
                new MacItem("Скопировать " + name, () => FileOps.ToClipboard(real, false)),
            });
            return items;
        }

        static void ShowMenu(int x, int y)
        {
            int icon = IconAt(x, y);
            var selected = icon >= 0 ? Selected() : new List<string>();
            var items = selected.Count > 0 ? FileItems(selected) : DesktopItems();
            MenuWindow.Open(items, x, y);
        }

        // ---------- меню вверху (его читает MyDockFinder) ----------

        static void BuildMenu(IntPtr hwnd)
        {
            var bar = CreateMenu();
            commands.Clear();
            void Menu(string title, params (string Text, Action Run)?[] items)
            {
                var popup = CreatePopupMenu();
                foreach (var i in items)
                {
                    if (i == null) { AppendMenu(popup, 0x800, IntPtr.Zero, null); continue; }
                    AppendMenu(popup, 0, (IntPtr)(0x200 + commands.Count), i.Value.Text);
                    commands.Add(i.Value.Run);
                }
                AppendMenu(bar, 0x10, popup, title);
            }
            (string, Action)? I(string text, Action run) => (text, run);
            string Folder(Environment.SpecialFolder f) => Environment.GetFolderPath(f);

            Menu("Файл",
                I("Новое окно Finder", () => Finder(Folder(Environment.SpecialFolder.UserProfile))),
                I("Новая папка", NewFolder),
                null,
                I("Открыть", () => OpenItems(Selected())),
                I("Свойства", () => Info(Selected())),
                I("Дублировать", () => Duplicate(Selected())),
                I("Переместить в Корзину", () => MoveToTrash(Selected())));
            Menu("Правка",
                I("Отменить", () => Keys(0x5A)),
                null,
                I("Вырезать", () => FileOps.ToClipboard(Selected().Where(IsReal), true)),
                I("Скопировать", () => FileOps.ToClipboard(Selected().Where(IsReal), false)),
                I("Вставить", () => FileOps.Paste(DesktopDir, false)),
                I("Выбрать все", () => Keys(0x41)));
            Menu("Вид",
                I("Крупные значки", () => IconSize(96)),
                I("Средние значки", () => IconSize(48)),
                I("Мелкие значки", () => IconSize(32)),
                null,
                I("Сортировать по имени", () => Sort("System.ItemNameDisplay")),
                I("Сортировать по типу", () => Sort("System.ItemTypeText")),
                I("Сортировать по дате изменения", () => Sort("System.DateModified")),
                I("Сортировать по размеру", () => Sort("System.Size")),
                null,
                I("Убрать", CleanUp),
                I("Обновить", Refresh));
            Menu("Переход",
                I("Компьютер", () => Start("shell:MyComputerFolder")),
                I("Домой", () => Finder(Folder(Environment.SpecialFolder.UserProfile))),
                I("Рабочий стол", () => Finder(DesktopDir)),
                I("Документы", () => Finder(Folder(Environment.SpecialFolder.MyDocuments))),
                I("Загрузки", () => Finder(Path.Combine(Folder(Environment.SpecialFolder.UserProfile), "Downloads"))),
                I("Программы", () => Finder(Folder(Environment.SpecialFolder.ProgramFiles))),
                null,
                I("Корзина", TrashWindow));
            Menu("Окно",
                I("Свернуть все", () => Windows("MinimizeAll")),
                I("Показать все", () => Windows("UndoMinimizeALL")));
            Menu("Справка",
                I("Справка Finder", Help));
            SetMenu(hwnd, bar);
        }
    }
}
