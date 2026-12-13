using System;
using System.Diagnostics;
using System.Runtime.InteropServices;
using Microsoft.Win32;

namespace MacSafari
{
    /// <summary>
    /// Регистрация в Windows как веб-браузера (только для текущего пользователя, права администратора не нужны).
    /// Назначить себя основным программа в Windows 11 не может — это делает человек в «Параметрах».
    /// </summary>
    static class DefaultBrowser
    {
        const string Id = "MacSafari", Page = "MacSafariHTML";
        const string Client = @"Software\Clients\StartMenuInternet\" + Id;

        [DllImport("shell32.dll")]
        static extern void SHChangeNotify(int e, uint flags, IntPtr a, IntPtr b);

        static string Exe => System.Reflection.Assembly.GetExecutingAssembly().Location;

        static void Set(string key, string name, string value)
        {
            using (var k = Registry.CurrentUser.CreateSubKey(key)) k.SetValue(name, value);
        }

        public static void Register()
        {
            var exe = Exe;
            var icon = exe + ",0";
            var classes = @"Software\Classes\" + Page;
            Set(classes, "", "Документ MacSafari");
            Set(classes, "URL Protocol", "");
            Set(classes + @"\DefaultIcon", "", icon);
            Set(classes + @"\shell\open\command", "", "\"" + exe + "\" \"%1\"");
            Set(classes + @"\Application", "ApplicationName", Id);
            Set(classes + @"\Application", "ApplicationIcon", icon);

            Set(Client, "", Id);
            Set(Client + @"\DefaultIcon", "", icon);
            Set(Client + @"\shell\open\command", "", "\"" + exe + "\"");
            var caps = Client + @"\Capabilities";
            Set(caps, "ApplicationName", Id);
            Set(caps, "ApplicationIcon", icon);
            Set(caps, "ApplicationDescription", "Браузер в стиле Safari из Catalina");
            Set(caps + @"\StartMenu", "StartMenuInternet", Id);
            foreach (var scheme in new[] { "http", "https" }) Set(caps + @"\URLAssociations", scheme, Page);
            foreach (var ext in new[] { ".htm", ".html", ".shtml", ".xht", ".xhtml" }) Set(caps + @"\FileAssociations", ext, Page);
            Set(@"Software\RegisteredApplications", Id, caps);
            SHChangeNotify(0x08000000, 0, IntPtr.Zero, IntPtr.Zero);
        }

        /// <summary>Если папку с программой перенесли, пути в реестре обновляются при следующем запуске.</summary>
        public static void Refresh()
        {
            try
            {
                using (var k = Registry.CurrentUser.OpenSubKey(Client + @"\shell\open\command"))
                    if (k != null && !string.Equals(k.GetValue("") as string, "\"" + Exe + "\"", StringComparison.OrdinalIgnoreCase)) Register();
            }
            catch (Exception) { }
        }

        /// <summary>Открывает страницу MacSafari в «Параметрах → Приложения по умолчанию».</summary>
        public static void OpenSettings() =>
            Process.Start(new ProcessStartInfo("ms-settings:defaultapps?registeredAppUser=" + Id) { UseShellExecute = true });
    }
}
