using System;
using System.IO;
using System.Windows;

namespace MacExplorer
{
    public partial class App : Application
    {
        protected override void OnStartup(StartupEventArgs e)
        {
            base.OnStartup(e);
            var args = e.Args;
            bool test = args.Length == 2 && args[0] == "--selftest";
            DispatcherUnhandledException += (s, a) =>
            {
                if (test) { File.AppendAllText(Path.Combine(args[1], "log.txt"), "CRASH " + a.Exception + "\n"); Environment.Exit(1); }
                MessageBox.Show(a.Exception.Message, "Ошибка");
                a.Handled = true;
            };
            Assets.Init();
            if (test) { SelfTest.Run(args[1]); return; }
            var start = args.Length > 0 && Directory.Exists(args[0]) ? args[0] : Environment.GetFolderPath(Environment.SpecialFolder.UserProfile);
            new MainWindow(start).Show();
        }
    }
}
