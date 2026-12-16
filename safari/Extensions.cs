using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Threading.Tasks;
using System.Web.Script.Serialization;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using Microsoft.Web.WebView2.Core;
using Microsoft.Web.WebView2.Wpf;

namespace MacSafari
{
    sealed class Extension
    {
        public string Id;       // как в Edge и Chrome
        public string Folder;   // папка версии с manifest.json
        public string Name, Popup, Icon;
    }

    /// <summary>Расширения, установленные в Edge или Chrome, можно включить и здесь.</summary>
    static class Extensions
    {
        public static readonly Dictionary<string, string> Popups = new Dictionary<string, string>(); // id → адрес окошка
        static readonly Dictionary<string, CoreWebView2BrowserExtension> loaded = new Dictionary<string, CoreWebView2BrowserExtension>();
        static Task loading;

        static Dictionary<string, object> Json(string file) =>
            new JavaScriptSerializer { MaxJsonLength = int.MaxValue }.DeserializeObject(File.ReadAllText(file)) as Dictionary<string, object>;

        static string Text(string folder, Dictionary<string, object> manifest, string value)
        {
            if (value == null || !value.StartsWith("__MSG_")) return value;
            var key = value.Substring(6).TrimEnd('_');
            foreach (var locale in new[] { "ru", manifest.TryGetValue("default_locale", out var d) ? d as string : null, "en", "en_US" })
            {
                if (locale == null) continue;
                var file = Path.Combine(folder, "_locales", locale, "messages.json");
                if (!File.Exists(file)) continue;
                var pair = Json(file)?.FirstOrDefault(m => string.Equals(m.Key, key, StringComparison.OrdinalIgnoreCase));
                if (pair?.Value is Dictionary<string, object> m2 && m2.TryGetValue("message", out var text)) return text as string;
            }
            return value;
        }

        public static List<Extension> Installed(string localAppData)
        {
            var list = new Dictionary<string, Extension>();
            foreach (var root in new[] { @"Microsoft\Edge\User Data", @"Google\Chrome\User Data" })
            {
                var users = Path.Combine(localAppData, root);
                if (!Directory.Exists(users)) continue;
                foreach (var profile in Directory.GetDirectories(users))
                {
                    var dir = Path.Combine(profile, "Extensions");
                    if (!Directory.Exists(dir)) continue;
                    foreach (var one in Directory.GetDirectories(dir))
                    {
                        var id = Path.GetFileName(one);
                        if (list.ContainsKey(id) || ICloud.IsOurs(id)) continue;
                        var version = Directory.GetDirectories(one).Where(v => File.Exists(Path.Combine(v, "manifest.json")))
                            .OrderByDescending(v => Directory.GetLastWriteTimeUtc(v)).FirstOrDefault();
                        if (version == null) continue;
                        try
                        {
                            var m = Json(Path.Combine(version, "manifest.json"));
                            if (m == null || m.ContainsKey("theme")) continue;
                            var e = new Extension { Id = id, Folder = version, Name = Text(version, m, m.TryGetValue("name", out var n) ? n as string : id) };
                            var action = (m.TryGetValue("action", out var a) || m.TryGetValue("browser_action", out a)) ? a as Dictionary<string, object> : null;
                            if (action != null && action.TryGetValue("default_popup", out var p)) e.Popup = (p as string)?.TrimStart('/');
                            if (m.TryGetValue("icons", out var icons) && icons is Dictionary<string, object> sizes)
                                e.Icon = sizes.OrderByDescending(s => int.TryParse(s.Key, out var z) ? z : 0).Select(s => s.Value as string).FirstOrDefault();
                            if (e.Icon != null) e.Icon = Path.Combine(version, e.Icon.TrimStart('/').Replace('/', '\\'));
                            list[id] = e;
                        }
                        catch (Exception) { }
                    }
                }
            }
            // распакованные расширения, добавленные вручную: Store.Root\unpacked\<имя>\manifest.json
            var own = Path.Combine(Store.Root, "unpacked");
            if (Directory.Exists(own))
                foreach (var folder in Directory.GetDirectories(own))
                {
                    var manifest = Path.Combine(folder, "manifest.json");
                    if (!File.Exists(manifest)) continue;
                    try
                    {
                        var m = Json(manifest);
                        if (m == null) continue;
                        var id = "unpacked-" + Path.GetFileName(folder);
                        var e = new Extension { Id = id, Folder = folder, Name = Text(folder, m, m.TryGetValue("name", out var n) ? n as string : id) };
                        var action = (m.TryGetValue("action", out var a2) || m.TryGetValue("browser_action", out a2)) ? a2 as Dictionary<string, object> : null;
                        if (action != null && action.TryGetValue("default_popup", out var p)) e.Popup = (p as string)?.TrimStart('/');
                        if (m.TryGetValue("icons", out var icons) && icons is Dictionary<string, object> sizes)
                            e.Icon = sizes.OrderByDescending(z => int.TryParse(z.Key, out var q) ? q : 0).Select(z => z.Value as string).FirstOrDefault();
                        if (e.Icon != null) e.Icon = Path.Combine(folder, e.Icon.TrimStart('/').Replace('/', '\\'));
                        list[id] = e;
                    }
                    catch (Exception) { }
                }
            return list.Values.OrderBy(e => e.Name, StringComparer.CurrentCultureIgnoreCase).ToList();
        }

        public static ImageSource Picture(Extension e)
        {
            try
            {
                if (e.Icon == null || !File.Exists(e.Icon)) return null;
                var b = new BitmapImage();
                b.BeginInit(); b.CacheOption = BitmapCacheOption.OnLoad; b.UriSource = new Uri(e.Icon); b.EndInit(); b.Freeze();
                return b;
            }
            catch (Exception) { return null; }
        }

        public static List<Extension> Enabled() =>
            Installed(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData)).Where(e => Store.Data.Extensions.Contains(e.Id)).ToList();

        public static Task LoadAll(CoreWebView2Profile profile) => loading ?? (loading = Load(profile));

        static async Task Load(CoreWebView2Profile profile)
        {
            foreach (var e in Enabled()) await Add(profile, e);
        }

        public static async Task<string> Add(CoreWebView2Profile profile, Extension e)
        {
            try
            {
                var target = Path.Combine(Store.Root, "extensions", e.Id, Path.GetFileName(e.Folder));
                if (!File.Exists(Path.Combine(target, "manifest.json"))) ICloud.Copy(e.Folder, target);
                var ext = await profile.AddBrowserExtensionAsync(target);
                await ext.EnableAsync(true);
                loaded[e.Id] = ext;
                if (e.Popup != null) Popups[e.Id] = "chrome-extension://" + ext.Id + "/" + e.Popup;
                return null;
            }
            catch (Exception x) { return x.Message; }
        }

        public static async Task Remove(CoreWebView2Profile profile, string id)
        {
            Popups.Remove(id);
            try
            {
                if (loaded.TryGetValue(id, out var ext)) { loaded.Remove(id); await ext.RemoveAsync(); }
            }
            catch (Exception) { }
        }
    }

    public partial class BrowserWindow
    {
        readonly StackPanel extensionButtons = new StackPanel { Orientation = Orientation.Horizontal };

        /// <summary>Кнопки включённых расширений стоят после кнопки боковой панели, как в Safari.</summary>
        internal void UpdateExtensionButtons()
        {
            extensionButtons.Children.Clear();
            // как в Safari без кнопок: расширения работают, а значки на панели только по желанию
            keyButton.Visibility = !isPrivate && Store.Data.ExtensionButtons && ICloud.PopupUrl != null ? Visibility.Visible : Visibility.Collapsed;
            if (isPrivate || !Store.Data.ExtensionButtons) return;
            foreach (var e in Extensions.Enabled().Where(x => Extensions.Popups.ContainsKey(x.Id)).Take(6))
            {
                var picture = Extensions.Picture(e);
                UIElement face = picture != null ? new Image { Source = picture, Width = 16, Height = 16 } : (UIElement)Ui.Text(e.Name.Substring(0, 1), 12);
                MacButton b = null;
                var url = Extensions.Popups[e.Id];
                b = Ui.Button(face, 30, () => ShowExtension(b, url), e.Name);
                b.Margin = new Thickness(8, 0, 0, 0);
                extensionButtons.Children.Add(b);
            }
        }

        async void ShowExtension(UIElement under, string url)
        {
            var view = new WebView2();
            var popup = new Popup
            {
                PlacementTarget = under.IsVisible ? under : field, Placement = PlacementMode.Bottom, StaysOpen = false, VerticalOffset = 4,
                Child = new Border { Width = 360, Height = 440, BorderBrush = Ui.Rgb(0x60000000), BorderThickness = new Thickness(1), Background = Brushes.White, Child = view }
            };
            popup.Closed += (s, e) => view.Dispose();
            popup.IsOpen = true;
            try
            {
                await view.EnsureCoreWebView2Async(await Environment_());
                view.CoreWebView2.WindowCloseRequested += (s, e) => popup.IsOpen = false;
                view.CoreWebView2.NewWindowRequested += (s, e) => { e.Handled = true; popup.IsOpen = false; NewTab(e.Uri, true); };
                view.CoreWebView2.Navigate(url);
            }
            catch (Exception) { popup.IsOpen = false; }
        }

        internal async Task<string> SetExtension(Extension e, bool on)
        {
            var core = tabs.FirstOrDefault(t => t.Core != null)?.Core;
            string error = null;
            Store.Data.Extensions.Remove(e.Id);
            if (on)
            {
                Store.Data.Extensions.Add(e.Id);
                if (core != null) error = await Extensions.Add(core.Profile, e);
                if (error != null) Store.Data.Extensions.Remove(e.Id);
            }
            else if (core != null) await Extensions.Remove(core.Profile, e.Id);
            Store.Save();
            foreach (var w in Application.Current.Windows.OfType<BrowserWindow>()) w.UpdateExtensionButtons();
            return error;
        }
    }
}
