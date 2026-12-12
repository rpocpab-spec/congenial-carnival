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
            bool picking = args.Length == 3 && args[0] == "--pick";
            DispatcherUnhandledException += (s, a) =>
            {
                if (picking) Environment.Exit(2);   // программа-хозяин откроет обычное окно Windows
                if (test) { File.AppendAllText(Path.Combine(args[1], "log.txt"), "CRASH " + a.Exception + "\n"); Environment.Exit(1); }
                MessageBox.Show(a.Exception.Message, "Ошибка");
                a.Handled = true;
            };
            if (args.Length == 2 && args[0] == "--dialogs")
            {
                if (args[1] == "on") FileDialogs.Enable(); else FileDialogs.Disable();
                Shutdown();
                return;
            }
            Assets.Init();
            if (picking) { Picker.Run(args[1], args[2]); return; }
            if (test) { SelfTest.Run(args[1]); return; }
            DefaultManager.Repair();
            FileDialogs.Repair();
            var path = args.Length > 0 ? DefaultManager.FromArgument(args[0]) : null;
            var start = path != null && Directory.Exists(path) ? path : Environment.GetFolderPath(Environment.SpecialFolder.UserProfile);
            new MainWindow(start).Show();
        }
    }
}
