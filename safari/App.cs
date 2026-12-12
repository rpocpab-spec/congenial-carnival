using System;
using System.IO;
using System.Linq;
using System.Windows;

namespace MacSafari
{
    static class Program
    {
        [STAThread]
        static int Main(string[] args)
        {
            var app = new Application { ShutdownMode = ShutdownMode.OnLastWindowClose };
            if (args.Length > 1 && args[0] == "--selftest") return SelfTest.Run(app, Path.GetFullPath(args[1]));
            var url = args.FirstOrDefault(a => !a.StartsWith("--"));
            if (url != null && File.Exists(url)) url = new Uri(Path.GetFullPath(url)).AbsoluteUri;
            app.Run(new BrowserWindow(false, url));
            return 0;
        }
    }
}
