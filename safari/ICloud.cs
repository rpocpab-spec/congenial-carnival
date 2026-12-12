using System;
using System.IO;
using System.Linq;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using Microsoft.Web.WebView2.Core;

namespace MacSafari
{
    /// <summary>Loads Apple's "iCloud Passwords" extension that is installed in Edge or Chrome.</summary>
    static class ICloud
    {
        static readonly string[] Ids = { "mfbcdcnpokpoajjciilocoachedjkima", "pejdijmoenmkgeppbflobdenhhabjlaj" };
        public static string PopupUrl;
        public static string Status = "не проверялось";
        static Task loading;

        public static string Find(string localAppData)
        {
            foreach (var root in new[] { @"Microsoft\Edge\User Data", @"Google\Chrome\User Data" })
            {
                var users = Path.Combine(localAppData, root);
                if (!Directory.Exists(users)) continue;
                foreach (var profile in Directory.GetDirectories(users))
                    foreach (var id in Ids)
                    {
                        var dir = Path.Combine(profile, "Extensions", id);
                        if (!Directory.Exists(dir)) continue;
                        var version = Directory.GetDirectories(dir).Where(v => File.Exists(Path.Combine(v, "manifest.json")))
                            .OrderByDescending(v => Directory.GetLastWriteTimeUtc(v)).FirstOrDefault();
                        if (version != null) return version;
                    }
            }
            return null;
        }

        public static bool IsOurs(string id) => Ids.Contains(id);

        internal static void Copy(string from, string to)
        {
            Directory.CreateDirectory(to);
            foreach (var f in Directory.GetFiles(from)) File.Copy(f, Path.Combine(to, Path.GetFileName(f)), true);
            // "_metadata" is written by the browser and is refused in an unpacked extension
            foreach (var d in Directory.GetDirectories(from))
                if (Path.GetFileName(d) != "_metadata") Copy(d, Path.Combine(to, Path.GetFileName(d)));
        }

        internal static void Forget() { loading = null; Status = "не проверялось"; }

        public static Task Load(CoreWebView2Profile profile) => loading ?? (loading = LoadOnce(profile));

        static async Task LoadOnce(CoreWebView2Profile profile)
        {
            try
            {
                var source = Find(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData));
                if (source == null) { Status = "расширение «Пароли iCloud» не найдено в Edge и Chrome"; return; }
                // one folder per version: the engine keeps using the folder it was given earlier
                var target = Path.Combine(Store.Root, "icloud-passwords", Path.GetFileName(source));
                if (!File.Exists(Path.Combine(target, "manifest.json"))) Copy(source, target);
                var ext = await profile.AddBrowserExtensionAsync(target);
                var popup = Regex.Match(File.ReadAllText(Path.Combine(target, "manifest.json")), "\"default_popup\"\\s*:\\s*\"([^\"]+)\"");
                if (popup.Success) PopupUrl = "chrome-extension://" + ext.Id + "/" + popup.Groups[1].Value.TrimStart('/');
                profile.IsPasswordAutosaveEnabled = false;
                Status = "подключено";
            }
            catch (Exception e) { Status = "не удалось подключить: " + e.Message; }
            finally
            {
                try { File.WriteAllText(Path.Combine(Store.Root, "icloud.txt"), Status); } catch (IOException) { }
            }
        }
    }
}
