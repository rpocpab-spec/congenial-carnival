using System;
using System.Diagnostics;
using System.IO;
using Microsoft.Win32;

namespace MacExplorer
{
    /// <summary>
    /// «Основной проводник»: папки, диски и Win+E открываются в этой программе.
    /// Пишется только в реестр текущего пользователя и полностью убирается обратно.
    /// </summary>
    static class DefaultManager
    {
        const string Verb = "MacExplorer";
        const string WinE = @"Software\Classes\CLSID\{52205fd8-5dfb-447d-801a-d0b52f2e83e1}";
        static readonly string[] Types = { @"Software\Classes\Directory\shell", @"Software\Classes\Drive\shell" };
        const string ZipCommand = @"Software\Classes\CompressedFolder\shell\open\command";
        const string Trash = @"Software\Classes\CLSID\{645FF040-5081-101B-9F08-00AA002F954E}";
        static string Exe => Process.GetCurrentProcess().MainModule.FileName;

        public static bool Enabled
        {
            get
            {
                using var k = Registry.CurrentUser.OpenSubKey(Types[0]);
                return k?.GetValue("") as string == Verb;
            }
        }

        public static void Enable()
        {
            foreach (var type in Types)
            {
                using (var c = Registry.CurrentUser.CreateSubKey(type + "\\" + Verb + "\\command")) c.SetValue("", "\"" + Exe + "\" \"%1\"");
                using (var s = Registry.CurrentUser.CreateSubKey(type)) s.SetValue("", Verb);
            }
            using (var z = Registry.CurrentUser.CreateSubKey(ZipCommand))
            {
                z.SetValue("", "\"" + Exe + "\" \"%1\"");
                z.SetValue("DelegateExecute", "");
            }
            // корзина с рабочего стола и из Dock
            using (var t = Registry.CurrentUser.CreateSubKey(Trash + @"\shell\open\command"))
            {
                t.SetValue("", "\"" + Exe + "\" --trash");
                t.SetValue("DelegateExecute", "");
            }
            using var e = Registry.CurrentUser.CreateSubKey(WinE + @"\shell\opennewwindow\command");
            e.SetValue("", "\"" + Exe + "\"");
            e.SetValue("DelegateExecute", "");
            TrashRedirect.Enable();
        }

        public static void Disable()
        {
            TrashRedirect.Disable();
            foreach (var type in Types)
            {
                Registry.CurrentUser.DeleteSubKeyTree(type + "\\" + Verb, false);
                using var s = Registry.CurrentUser.OpenSubKey(type, true);
                if (s?.GetValue("") as string == Verb) s.DeleteValue("", false);
            }
            Registry.CurrentUser.DeleteSubKeyTree(WinE, false);
            Registry.CurrentUser.DeleteSubKeyTree(Trash + @"\shell\open", false);
            Registry.CurrentUser.DeleteSubKeyTree(@"Software\Classes\CompressedFolder\shell\open", false);
        }

        /// <summary>Если программу переложили в другое место, переписывает пути.</summary>
        public static void Repair()
        {
            try
            {
                if (Enabled) Enable(); // переписывает пути и добавляет то, что появилось в новой версии
            }
            catch { }
        }

        /// <summary>Путь из командной строки: для дисков Windows передаёт "C:\", где \" съедает кавычку.</summary>
        public static string FromArgument(string arg)
        {
            var p = arg.TrimEnd('"');
            if (p.Length == 2 && p[1] == ':') p += "\\";
            return p;
        }
    }
}
