using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Net;
using System.Net.Http;
using System.Text.RegularExpressions;
using System.Threading.Tasks;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace MacSafari
{
    /// <summary>
    /// Значки сайтов для плиток начальной страницы, с кэшем на диске. Как и Safari, берёт крупный значок
    /// сайта (apple-touch-icon); если его нет по обычному адресу, ищет ссылки в самой странице, а в крайнем
    /// случае показывает маленький favicon на белой плитке.
    /// </summary>
    static class Icons
    {
        const int Large = 48, Enough = 120;
        static readonly Dictionary<string, ImageSource> cache = new Dictionary<string, ImageSource>();
        static readonly HashSet<string> asked = new HashSet<string>();
        static HttpClient http;
        public static event Action Changed;

        static string Folder => Path.Combine(Store.Root, "icons2");
        static string FileFor(string host, bool small = false) => Path.Combine(Folder, string.Join("_", host.Split(Path.GetInvalidFileNameChars())) + (small ? ".small" : ".img"));

        /// <summary>Самый крупный кадр картинки (в .ico их несколько).</summary>
        internal static BitmapSource Decode(byte[] bytes)
        {
            try
            {
                var d = BitmapDecoder.Create(new MemoryStream(bytes), BitmapCreateOptions.None, BitmapCacheOption.OnLoad);
                var f = d.Frames.OrderByDescending(x => x.PixelWidth).ThenByDescending(x => x.Format.BitsPerPixel).First();
                if (f.CanFreeze) f.Freeze();
                return f;
            }
            catch (Exception) { return null; }
        }

        static BitmapSource Read(string file)
        {
            try { return File.Exists(file) ? Decode(File.ReadAllBytes(file)) : null; }
            catch (IOException) { return null; }
        }

        /// <summary>Значок с прозрачными углами или мелкий: ему нужна белая плитка с полями.</summary>
        public static bool NeedsTile(ImageSource icon) => icon is BitmapSource b && (b.PixelWidth < 82 || Transparent(b));

        /// <summary>Прозрачные углы: у картинки нет своего фона.</summary>
        public static bool Transparent(ImageSource icon)
        {
            if (!(icon is BitmapSource b) || b.PixelWidth < 4 || b.PixelHeight < 4) return false;
            var c = new FormatConvertedBitmap(b, PixelFormats.Bgra32, null, 0);
            var pixel = new byte[4];
            int clear = 0;
            foreach (var (x, y) in new[] { (1, 1), (b.PixelWidth - 2, 1), (1, b.PixelHeight - 2), (b.PixelWidth - 2, b.PixelHeight - 2) })
            {
                c.CopyPixels(new System.Windows.Int32Rect(x, y, 1, 1), pixel, 4, 0);
                if (pixel[3] < 200) clear++;
            }
            return clear >= 3;
        }

        public static ImageSource Get(string url)
        {
            if (!Uri.TryCreate(url, UriKind.Absolute, out var u) || (u.Scheme != "https" && u.Scheme != "http")) return null;
            if (cache.TryGetValue(u.Host, out var i)) return i;
            var large = Read(FileFor(u.Host));
            if (large != null) return cache[u.Host] = large;
            if (!BrowserWindow.Silent && asked.Add(u.Host)) { var ignored = Find(u.Host); }
            return Read(FileFor(u.Host, true));
        }

        /// <summary>Значки, о которых сообщила сама открытая страница.</summary>
        public static async void Offer(string pageUrl, IEnumerable<string> iconUrls)
        {
            if (!Uri.TryCreate(pageUrl, UriKind.Absolute, out var u) || !u.Scheme.StartsWith("http") || Read(FileFor(u.Host))?.PixelWidth >= Enough) return;
            foreach (var x in iconUrls.Take(4))
                if (x.StartsWith("https://") && asked.Add(u.Host + " " + x) && await Try(u.Host, x)) return;
        }

        /// <summary>Значок вкладки, который браузер уже скачал: запасной вариант, когда крупного нет.</summary>
        public static void OfferSmall(string pageUrl, byte[] png)
        {
            if (Uri.TryCreate(pageUrl, UriKind.Absolute, out var u) && u.Scheme.StartsWith("http")) Keep(u.Host, png, Decode(png));
        }

        static HttpClient Client()
        {
            if (http != null) return http;
            http = new HttpClient(new HttpClientHandler { AutomaticDecompression = DecompressionMethods.GZip | DecompressionMethods.Deflate })
            { Timeout = TimeSpan.FromSeconds(10), MaxResponseContentBufferSize = 6_000_000 };
            // как настоящий Safari: тогда сайты отдают ссылки на apple-touch-icon
            http.DefaultRequestHeaders.TryAddWithoutValidation("User-Agent", "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/13.0 Safari/605.1.15");
            http.DefaultRequestHeaders.TryAddWithoutValidation("Accept-Language", "ru");
            return http;
        }

        internal static async Task<bool> Find(string host)
        {
            var site = "https://" + host;
            if (await Try(host, site + "/apple-touch-icon.png") || await Try(host, site + "/apple-touch-icon-precomposed.png")) return true;
            // нашёлся только мелкий — ищем дальше в разметке страницы что-нибудь чётче
            try
            {
                var html = await Client().GetStringAsync(site + "/");
                foreach (var x in Links(html, new Uri(site + "/")).Take(5))
                    if (await Try(host, x)) return true;
            }
            catch (Exception) { }
            return await Try(host, site + "/favicon.ico") || Read(FileFor(host)) != null;
        }

        static string Attribute(string tag, string name)
        {
            var m = Regex.Match(tag, "\\s" + name + "\\s*=\\s*(\"([^\"]*)\"|'([^']*)'|([^\\s>]+))", RegexOptions.IgnoreCase);
            return m.Success ? WebUtility.HtmlDecode(m.Groups[2].Value + m.Groups[3].Value + m.Groups[4].Value) : "";
        }

        /// <summary>Ссылки на значки в разметке: сначала apple-touch-icon, потом по убыванию размера.</summary>
        internal static IEnumerable<string> Links(string html, Uri page)
        {
            var found = new List<(int Rank, string Url)>();
            foreach (Match m in Regex.Matches(html, "<(link|meta)\\b[^>]*>", RegexOptions.IgnoreCase))
            {
                var tag = m.Value;
                var rel = Attribute(tag, "rel").ToLowerInvariant();
                string href = null;
                int rank = 0;
                if (rel.Contains("apple-touch-icon")) { href = Attribute(tag, "href"); rank = 10000; }
                else if (rel.Split(' ').Contains("icon")) { href = Attribute(tag, "href"); }
                else if (Attribute(tag, "itemprop") == "image") { href = Attribute(tag, "content"); rank = 100; }
                if (string.IsNullOrEmpty(href) || href.StartsWith("data:") || href.Split('?')[0].EndsWith(".svg")) continue;
                int.TryParse(Attribute(tag, "sizes").Split('x', 'X')[0], out var size);
                if (Uri.TryCreate(page, href, out var full) && full.Scheme == "https") found.Add((rank + size, full.AbsoluteUri));
            }
            return found.OrderByDescending(x => x.Rank).Select(x => x.Url).Distinct();
        }

        /// <summary>Скачивает значок; true, если он достаточно крупный и больше искать нечего.</summary>
        static async Task<bool> Try(string host, string url)
        {
            try
            {
                var bytes = await Client().GetByteArrayAsync(url);
                return Keep(host, bytes, Decode(bytes));
            }
            catch (Exception) { return false; }
        }

        static bool Keep(string host, byte[] bytes, BitmapSource picture)
        {
            if (picture == null || picture.PixelWidth < 16 || Math.Abs(picture.PixelWidth - picture.PixelHeight) > picture.PixelWidth / 4) return false;
            var large = picture.PixelWidth >= Large;
            try
            {
                var file = FileFor(host, !large);
                if (Read(file)?.PixelWidth >= picture.PixelWidth) return false;
                Directory.CreateDirectory(Folder);
                File.WriteAllBytes(file, bytes);
            }
            catch (IOException) { return false; }
            if (large) cache[host] = picture;
            Changed?.Invoke();
            return picture.PixelWidth >= Enough;
        }
    }
}
