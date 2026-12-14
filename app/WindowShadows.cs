using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Windows;
using System.Windows.Threading;
using Microsoft.Win32;

namespace MacExplorer
{
    /// <summary>
    /// Тени как в Catalina у окон всех программ: фоновый процесс кладёт под каждое обычное окно свою тень.
    /// Чужие программы не меняются; выключение убирает всё.
    /// </summary>
    static class WindowShadows
    {
        const string Run = @"Software\Microsoft\Windows\CurrentVersion\Run", Value = "MacExplorerShadows";
        const string StopName = "MacExplorer.Shadows.Stop", OneName = "MacExplorer.Shadows.One";

        delegate bool EnumProc(IntPtr h, IntPtr p);
        [StructLayout(LayoutKind.Sequential)] struct RECT { public int Left, Top, Right, Bottom; }
        [StructLayout(LayoutKind.Sequential)] struct MONITORINFO { public int Size; public RECT Monitor, Work; public int Flags; }
        [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc f, IntPtr p);
        [DllImport("user32.dll")] static extern bool IsWindow(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
        [DllImport("user32.dll")] static extern bool IsIconic(IntPtr h);
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr h, int index);
        [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int max);
        [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr h, out RECT r);
        [DllImport("user32.dll")] static extern IntPtr MonitorFromWindow(IntPtr h, int flags);
        [DllImport("user32.dll")] static extern bool GetMonitorInfo(IntPtr m, ref MONITORINFO info);
        [DllImport("dwmapi.dll")] static extern int DwmGetWindowAttribute(IntPtr h, int attr, out int value, int size);

        public static bool Enabled
        {
            get
            {
                using var k = Registry.CurrentUser.OpenSubKey(Run);
                return k?.GetValue(Value) != null;
            }
        }

        static void Start() => Process.Start(new ProcessStartInfo(Process.GetCurrentProcess().MainModule.FileName, "--shadows-agent") { UseShellExecute = false });

        public static void Enable()
        {
            using (var k = Registry.CurrentUser.CreateSubKey(Run))
                k.SetValue(Value, "\"" + Process.GetCurrentProcess().MainModule.FileName + "\" --shadows-agent");
            Start();
        }

        public static void Disable()
        {
            using (var k = Registry.CurrentUser.OpenSubKey(Run, true)) k?.DeleteValue(Value, false);
            if (EventWaitHandle.TryOpenExisting(StopName, out var stop)) { stop.Set(); stop.Dispose(); }
        }

        /// <summary>После переноса программы переписывает путь; запускает процесс, если он не работает.</summary>
        public static void Repair()
        {
            try { if (Enabled) Enable(); }
            catch { }
        }

        static Mutex one;

        public static void Agent(Application app)
        {
            one = new Mutex(true, OneName, out bool first);
            if (!first) { app.Shutdown(); return; }
            app.ShutdownMode = ShutdownMode.OnExplicitShutdown;
            var stop = new EventWaitHandle(false, EventResetMode.ManualReset, StopName);
            stop.Reset();
            var log = Environment.GetEnvironmentVariable("MACEXPLORER_SHADOWS_LOG");

            var shadows = new Dictionary<IntPtr, Shadow>();
            var skip = new Dictionary<uint, bool>();
            bool initial = true;

            // у своих программ тень уже есть, а Dock и панель MyDockFinder в ней не нуждаются
            bool Skipped(uint pid)
            {
                if (skip.TryGetValue(pid, out var s)) return s;
                try
                {
                    using var p = Process.GetProcessById((int)pid);
                    s = new[] { "MacExplorer", "MacSafari", "Dock_64", "Dock_32", "MyDockFinder", "Dock" }.Contains(p.ProcessName.Split('.')[0], StringComparer.OrdinalIgnoreCase);
                }
                catch { s = true; }
                return skip[pid] = s;
            }

            bool Wanted(IntPtr h)
            {
                if (!IsWindowVisible(h) || IsIconic(h)) return false;
                if (DwmGetWindowAttribute(h, 14, out var cloaked, 4) == 0 && cloaked != 0) return false;
                int style = GetWindowLong(h, -16), ex = GetWindowLong(h, -20);
                // дочерние, служебные, сквозные и неактивируемые окна без тени
                if ((style & 0x40000000) != 0 || (ex & (0x80 | 0x20 | 0x08000000)) != 0) return false;
                if ((style & 0x00C00000) != 0x00C00000 && (style & 0x00040000) == 0) return false;
                GetWindowThreadProcessId(h, out var pid);
                if (Skipped(pid)) return false;
                var name = new StringBuilder(128);
                GetClassName(h, name, 128);
                var c = name.ToString();
                if (c == "Progman" || c == "WorkerW" || c == "Shell_TrayWnd") return false;
                if (!GetWindowRect(h, out var r) || r.Right - r.Left < 160 || r.Bottom - r.Top < 90) return false;
                // на весь экран (игры, видео) — тени не видно
                var info = new MONITORINFO { Size = Marshal.SizeOf(typeof(MONITORINFO)) };
                if (GetMonitorInfo(MonitorFromWindow(h, 2), ref info) && r.Left <= info.Monitor.Left && r.Top <= info.Monitor.Top && r.Right >= info.Monitor.Right && r.Bottom >= info.Monitor.Bottom) return false;
                return true;
            }

            void Scan()
            {
                EnumWindows((h, p) =>
                {
                    if (shadows.ContainsKey(h) || !Wanted(h)) return true;
                    shadows[h] = new Shadow(h, !initial);
                    if (!string.IsNullOrEmpty(log))
                    {
                        var name = new StringBuilder(128);
                        GetClassName(h, name, 128);
                        try { File.AppendAllText(log, "shadow " + name + "\n"); } catch { }
                    }
                    return true;
                }, IntPtr.Zero);
                initial = false;
            }

            int tick = 0;
            var timer = new DispatcherTimer(DispatcherPriority.Render) { Interval = TimeSpan.FromMilliseconds(15) };
            timer.Tick += (s, e) =>
            {
                if (tick++ % 10 == 0)
                {
                    foreach (var h in shadows.Keys.Where(h => !IsWindow(h)).ToList()) { shadows[h].Remove(); shadows.Remove(h); }
                    if (tick % 3000 < 10) skip.Clear();   // номера процессов переиспользуются
                    Scan();
                }
                foreach (var shadow in shadows.Values) shadow.Follow();
            };
            Scan();
            timer.Start();

            ThreadPool.RegisterWaitForSingleObject(stop, (s, timedOut) => app.Dispatcher.BeginInvoke((Action)(() =>
            {
                timer.Stop();
                foreach (var shadow in shadows.Values) shadow.Remove();
                if (!string.IsNullOrEmpty(log)) try { File.AppendAllText(log, "stopped\n"); } catch { }
                app.Shutdown();
            })), null, -1, true);
        }
    }
}
