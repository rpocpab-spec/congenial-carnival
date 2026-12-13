using System;
using System.Diagnostics;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Windows;
using System.Windows.Threading;
using Microsoft.Win32;

namespace MacExplorer
{
    /// <summary>
    /// Корзину часто открывают командой «explorer.exe shell:RecycleBinFolder» (так делает и MyDockFinder):
    /// настройку реестра она не спрашивает. Поэтому маленький фоновый процесс замечает окно проводника
    /// с корзиной, закрывает его и открывает нашу.
    /// </summary>
    static class TrashRedirect
    {
        const string Run = @"Software\Microsoft\Windows\CurrentVersion\Run", Value = "MacExplorerTrash";
        const string StopName = "MacExplorer.Trash.Stop", OneName = "MacExplorer.Trash.One";
        const string BinId = "::{645FF040-5081-101B-9F08-00AA002F954E}";

        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern IntPtr FindWindowEx(IntPtr parent, IntPtr after, string cls, string title);
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder s, int max);
        [DllImport("user32.dll")] static extern bool ShowWindow(IntPtr h, int cmd);

        static string Exe => Process.GetCurrentProcess().MainModule.FileName;

        public static void Enable()
        {
            using (var k = Registry.CurrentUser.CreateSubKey(Run)) k.SetValue(Value, "\"" + Exe + "\" --trash-agent");
            Process.Start(new ProcessStartInfo(Exe, "--trash-agent") { UseShellExecute = false });
        }

        public static void Disable()
        {
            using (var k = Registry.CurrentUser.OpenSubKey(Run, true)) k?.DeleteValue(Value, false);
            if (EventWaitHandle.TryOpenExisting(StopName, out var stop)) { stop.Set(); stop.Dispose(); }
        }

        static Mutex one;

        static object Get(object o, string name, params object[] args) =>
            o.GetType().InvokeMember(name, BindingFlags.GetProperty | BindingFlags.InvokeMethod, null, o, args);

        public static void Agent(Application app)
        {
            one = new Mutex(true, OneName, out bool first);
            if (!first) { app.Shutdown(); return; }
            app.ShutdownMode = ShutdownMode.OnExplicitShutdown;
            var stop = new EventWaitHandle(false, EventResetMode.ManualReset, StopName);
            stop.Reset();

            var shell = Activator.CreateInstance(Type.GetTypeFromProgID("Shell.Application"));
            var title = (string)Get(Get(shell, "NameSpace", 10), "Title");   // «Корзина» на языке системы

            bool Looks()
            {
                var text = new StringBuilder(260);
                for (var h = FindWindowEx(IntPtr.Zero, IntPtr.Zero, "CabinetWClass", null); h != IntPtr.Zero; h = FindWindowEx(IntPtr.Zero, h, "CabinetWClass", null))
                {
                    text.Length = 0;
                    GetWindowText(h, text, text.Capacity);
                    if (text.ToString().StartsWith(title, StringComparison.CurrentCultureIgnoreCase)) return true;
                }
                return false;
            }

            var timer = new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(100) };
            timer.Tick += (s, e) =>
            {
                try
                {
                    if (!Looks()) return;
                    var windows = Get(shell, "Windows");
                    for (int i = (int)Get(windows, "Count") - 1; i >= 0; i--)
                    {
                        var w = Get(windows, "Item", i);
                        if (w == null) continue;
                        // название папки с таким же именем не в счёт: сверяем, что открыта именно корзина
                        var path = (string)Get(Get(Get(Get(w, "Document"), "Folder"), "Self"), "Path");
                        if (!string.Equals(path, BinId, StringComparison.OrdinalIgnoreCase)) continue;
                        ShowWindow(new IntPtr(Convert.ToInt64(Get(w, "HWND"))), 0);
                        Get(w, "Quit");
                        Process.Start(new ProcessStartInfo(Exe, "--trash") { UseShellExecute = false });
                    }
                }
                catch { }   // окно ещё открывается или уже закрылось
            };
            timer.Start();

            ThreadPool.RegisterWaitForSingleObject(stop, (s, timedOut) => app.Dispatcher.BeginInvoke((Action)(() => { timer.Stop(); app.Shutdown(); })), null, -1, true);
        }
    }
}
