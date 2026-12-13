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
            if (args.Length == 1 && args[0] == "--corners-agent") { Corners.Agent(this); return; }
            if (args.Length == 2 && args[0] == "--corners")
            {
                if (args[1] == "on") Corners.Enable(); else Corners.Disable();
                Shutdown();
                return;
            }
            if (args.Length == 1 && args[0] == "--trash-agent") { TrashRedirect.Agent(this); return; }
            if (args.Length == 1 && args[0] == "--shadows-agent") { WindowShadows.Agent(this); return; }
            if (args.Length == 2 && args[0] == "--shadows")
            {
                if (args[1] == "on") WindowShadows.Enable(); else WindowShadows.Disable();
                Shutdown();
                return;
            }
            if (args.Length == 2 && args[0] == "--default")
            {
                if (args[1] == "on") DefaultManager.Enable(); else DefaultManager.Disable();
                Shutdown();
                return;
            }
            Corners.ForOwnWindows();
            Shadow.Watch();
            Assets.Init();
            if (args.Length == 1 && args[0] == "--desktop-agent") { DesktopAgent.Agent(this); return; }
            if (args.Length == 2 && args[0] == "--desktop")
            {
                if (args[1] == "on") DesktopAgent.Enable(); else DesktopAgent.Disable();
                Shutdown();
                return;
            }
            if (picking) { Picker.Run(args[1], args[2]); return; }
            if (test) { SelfTest.Run(args[1]); return; }
            DefaultManager.Repair();
            FileDialogs.Repair();
            Corners.Repair();
            WindowShadows.Repair();
            DesktopAgent.Repair();
            if (args.Length == 1 && args[0] == "--trash") { new MainWindow(Bin.Path).Show(); return; }
            var path = args.Length > 0 ? DefaultManager.FromArgument(args[0]) : null;
            var start = path != null && Directory.Exists(path) ? path : Environment.GetFolderPath(Environment.SpecialFolder.UserProfile);
            // открыли архив (из браузера, Claude и т. п.): показываем его папку и распаковываем рядом
            bool archive = path != null && File.Exists(path) && path.EndsWith(".zip", StringComparison.OrdinalIgnoreCase);
            if (archive) start = Path.GetDirectoryName(Path.GetFullPath(path));
            var window = new MainWindow(start);
            window.Show();
            if (archive) window.Unzip(path);
            // вторым аргументом приходит файл, который надо выделить (так делает Safari в «Загрузках»)
            else if (args.Length == 2 && File.Exists(args[1])) window.ShowFile(args[1]);
        }
    }
}
