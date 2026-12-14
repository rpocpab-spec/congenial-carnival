using System;
using System.Diagnostics;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Windows;
using Microsoft.Win32;

namespace MacExplorer
{
    /// <summary>
    /// Углы окон как в Catalina: у Windows 11 есть «малое скругление» (4 px вместо 8).
    /// Свои окна получают его всегда; для остальных программ работает маленький фоновый процесс.
    /// Системные файлы не меняются, выключение возвращает всё как было.
    /// </summary>
    static class Corners
    {
        const int Default = 0, Small = 3;
        const string Run = @"Software\Microsoft\Windows\CurrentVersion\Run", Value = "MacExplorerCorners";
        const string StopName = "MacExplorer.Corners.Stop", OneName = "MacExplorer.Corners.One";

        delegate void WinEvent(IntPtr hook, uint ev, IntPtr hwnd, int obj, int child, uint thread, uint time);
        delegate bool EnumProc(IntPtr h, IntPtr p);
        [DllImport("user32.dll")] static extern IntPtr SetWinEventHook(uint min, uint max, IntPtr module, WinEvent proc, uint pid, uint tid, uint flags);
        [DllImport("user32.dll")] static extern bool UnhookWinEvent(IntPtr h);
        [DllImport("user32.dll")] static extern bool EnumWindows(EnumProc f, IntPtr p);
        [DllImport("user32.dll")] static extern IntPtr GetAncestor(IntPtr h, int flags);
        [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr h);
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr h, int index);
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetClassName(IntPtr h, StringBuilder s, int max);
        [DllImport("dwmapi.dll")] static extern int DwmSetWindowAttribute(IntPtr h, int attr, ref int value, int size);

        static int Set(IntPtr h, int preference) => DwmSetWindowAttribute(h, 33, ref preference, 4);

        /// <summary>Все собственные окна программы.</summary>
        public static void ForOwnWindows() =>
            EventManager.RegisterClassHandler(typeof(Window), FrameworkElement.LoadedEvent, new RoutedEventHandler((s, e) =>
            {
                var w = (Window)s;
                // прозрачные окна (тень) рисуют свои края сами: со скруглением Windows обвела бы их рамкой
                if (w.AllowsTransparency || w is NotificationPanel) return;
                var h = new System.Windows.Interop.WindowInteropHelper(w).Handle;
                if (h != IntPtr.Zero) Set(h, Small);
            }));

        public static bool Enabled
        {
            get
            {
                using var k = Registry.CurrentUser.OpenSubKey(Run);
                return k?.GetValue(Value) != null;
            }
        }

        static void Start() => Process.Start(new ProcessStartInfo(Process.GetCurrentProcess().MainModule.FileName, "--corners-agent") { UseShellExecute = false });

        public static void Enable()
        {
            using (var k = Registry.CurrentUser.CreateSubKey(Run))
                k.SetValue(Value, "\"" + Process.GetCurrentProcess().MainModule.FileName + "\" --corners-agent");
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
        static WinEvent keep; // чтобы делегат не собрал сборщик мусора

        /// <summary>Фоновый процесс: без окон, ждёт новых окон и меняет им скругление.</summary>
        public static void Agent(Application app)
        {
            one = new Mutex(true, OneName, out bool first);
            if (!first) { app.Shutdown(); return; }
            app.ShutdownMode = ShutdownMode.OnExplicitShutdown;
            var stop = new EventWaitHandle(false, EventResetMode.ManualReset, StopName);
            stop.Reset();
            var log = Environment.GetEnvironmentVariable("MACEXPLORER_CORNERS_LOG");

            void Apply(IntPtr h, int preference)
            {
                if (h == IntPtr.Zero || GetAncestor(h, 2) != h || !IsWindowVisible(h)) return;
                // только обычные окна (с заголовком или изменяемой рамкой): меню и подсказки не трогаем
                int style = GetWindowLong(h, -16);
                if ((style & 0x00C00000) != 0x00C00000 && (style & 0x00040000) == 0) return;
                int hr = Set(h, preference);
                if (string.IsNullOrEmpty(log)) return;
                var name = new StringBuilder(128);
                GetClassName(h, name, 128);
                try { File.AppendAllText(log, name + " preference=" + preference + " hr=" + hr + "\n"); } catch { }
            }
            void All(int preference) => EnumWindows((h, p) => { Apply(h, preference); return true; }, IntPtr.Zero);

            keep = (hook, ev, h, obj, child, thread, time) => { if (obj == 0 && child == 0) Apply(h, Small); };
            var shown = SetWinEventHook(0x8002, 0x8002, IntPtr.Zero, keep, 0, 0, 0);       // окно показано
            var front = SetWinEventHook(0x0003, 0x0003, IntPtr.Zero, keep, 0, 0, 0);       // окно стало активным
            All(Small);

            ThreadPool.RegisterWaitForSingleObject(stop, (s, timedOut) => app.Dispatcher.BeginInvoke((Action)(() =>
            {
                UnhookWinEvent(shown);
                UnhookWinEvent(front);
                All(Default);
                app.Shutdown();
            })), null, -1, true);
        }
    }
}
