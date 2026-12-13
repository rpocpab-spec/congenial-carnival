using System;
using System.IO;
using System.Linq;
using System.Threading;
using System.Windows;
using System.Windows.Threading;

namespace MacSafari
{
    static class Program
    {
        [STAThread]
        static int Main(string[] args)
        {
            // code that awaits before app.Run must still come back to this thread
            SynchronizationContext.SetSynchronizationContext(new DispatcherSynchronizationContext(Dispatcher.CurrentDispatcher));
            var app = new Application { ShutdownMode = ShutdownMode.OnLastWindowClose };
            Shadow.Watch();
            if (args.Length > 1 && args[0] == "--selftest") return SelfTest.Run(app, Path.GetFullPath(args[1]));
            var url = args.FirstOrDefault(a => !a.StartsWith("--"));
            if (url != null && File.Exists(url)) url = new Uri(Path.GetFullPath(url)).AbsoluteUri;
            if (!Single.First() && Single.Send(url ?? "")) return 0;
            DefaultBrowser.Refresh();
            Single.Listen(Dispatcher.CurrentDispatcher, Single.Open);
            app.Run(new BrowserWindow(false, url));
            return 0;
        }
    }
}
