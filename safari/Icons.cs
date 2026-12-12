using System;
using System.Collections.Generic;
using System.IO;
using System.Net.Http;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace MacSafari
{
    /// <summary>Крупные значки сайтов для плиток начальной страницы (apple-touch-icon), с кэшем на диске.</summary>
    static class Icons
    {
        static readonly Dictionary<string, ImageSource> cache = new Dictionary<string, ImageSource>();
        static readonly HashSet<string> asked = new HashSet<string>();
        static HttpClient http;
        public static event Action Changed;

        static string Folder => Path.Combine(Store.Root, "icons");
        static string FileFor(string host) => Path.Combine(Folder, string.Join("_", host.Split(Path.GetInvalidFileNameChars())) + ".img");

        static BitmapImage Decode(byte[] bytes)
        {
            try
            {
                var b = new BitmapImage();
                b.BeginInit(); b.CacheOption = BitmapCacheOption.OnLoad; b.StreamSource = new MemoryStream(bytes); b.EndInit(); b.Freeze();
                return b;
            }
            catch (Exception) { return null; }
        }

        public static ImageSource Get(string url)
        {
            if (!Uri.TryCreate(url, UriKind.Absolute, out var u) || (u.Scheme != "https" && u.Scheme != "http")) return null;
            if (cache.TryGetValue(u.Host, out var i)) return i;
            try { if (File.Exists(FileFor(u.Host))) return cache[u.Host] = Decode(File.ReadAllBytes(FileFor(u.Host))); }
            catch (IOException) { }
            if (!BrowserWindow.Silent) Fetch(u.Host, "https://" + u.Host + "/apple-touch-icon.png");
            return null;
        }

        /// <summary>Значок, о котором сообщила сама открытая страница.</summary>
        public static void Offer(string pageUrl, string iconUrl)
        {
            if (Uri.TryCreate(pageUrl, UriKind.Absolute, out var u) && u.Scheme.StartsWith("http") && iconUrl.StartsWith("https://") && !File.Exists(FileFor(u.Host)))
                Fetch(u.Host, iconUrl);
        }

        static async void Fetch(string host, string url)
        {
            if (!asked.Add(host + url)) return;
            try
            {
                if (http == null) http = new HttpClient { Timeout = TimeSpan.FromSeconds(10), MaxResponseContentBufferSize = 2_000_000 };
                var bytes = await http.GetByteArrayAsync(url);
                var picture = Decode(bytes);
                if (picture == null || picture.PixelWidth < 48) return;
                Directory.CreateDirectory(Folder);
                File.WriteAllBytes(FileFor(host), bytes);
                cache[host] = picture;
                Changed?.Invoke();
            }
            catch (Exception) { }
        }
    }
}
