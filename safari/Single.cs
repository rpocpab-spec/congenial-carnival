using System;
using System.IO;
using System.IO.Pipes;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using System.Threading;
using System.Windows;
using System.Windows.Interop;
using System.Windows.Threading;

namespace MacSafari
{
    /// <summary>
    /// Одна запущенная программа на пользователя: ссылка из другого приложения открывается новой вкладкой
    /// в уже открытом окне, а не во второй копии (две копии затирали бы друг другу историю и настройки).
    /// </summary>
    static class Single
    {
        static Mutex mutex;
        static string PipeName => "MacSafari-" + new string(Environment.UserName.Where(char.IsLetterOrDigit).ToArray()) + "-" + System.Diagnostics.Process.GetCurrentProcess().SessionId;

        [DllImport("user32.dll")] static extern bool AllowSetForegroundWindow(int process);
        [DllImport("user32.dll")] static extern bool SetForegroundWindow(IntPtr window);

        public static bool First()
        {
            mutex = new Mutex(true, @"Local\MacSafari.single", out var first);
            return first;
        }

        public static bool Send(string url)
        {
            try
            {
                using (var pipe = new NamedPipeClientStream(".", PipeName, PipeDirection.Out))
                {
                    pipe.Connect(3000);
                    AllowSetForegroundWindow(-1);
                    var data = Encoding.UTF8.GetBytes(url + "\n");
                    pipe.Write(data, 0, data.Length);
                }
                return true;
            }
            catch (Exception) { return false; }
        }

        public static void Listen(Dispatcher ui, Action<string> open)
        {
            var name = PipeName;
            new Thread(() =>
            {
                while (true)
                {
                    try
                    {
                        using (var pipe = new NamedPipeServerStream(name, PipeDirection.In, 1))
                        {
                            pipe.WaitForConnection();
                            var url = new StreamReader(pipe, Encoding.UTF8).ReadLine();
                            if (url != null) ui.BeginInvoke(new Action(() => open(url)));
                        }
                    }
                    catch (Exception) { Thread.Sleep(500); }
                }
            }) { IsBackground = true }.Start();
        }

        public static void Open(string url)
        {
            var all = Application.Current.Windows.OfType<BrowserWindow>().Where(w => !w.IsPrivate && w.IsVisible).ToList();
            var window = all.FirstOrDefault(w => w == BrowserWindow.LastActive) ?? all.FirstOrDefault();
            if (window == null || url.Length == 0)
            {
                window = new BrowserWindow(false, url.Length == 0 ? null : url);
                window.Show();
            }
            else window.NewTab(url, true);
            if (window.WindowState == WindowState.Minimized) SystemCommands.RestoreWindow(window);
            window.Activate();
            SetForegroundWindow(new WindowInteropHelper(window).Handle);
        }
    }
}
