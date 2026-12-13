using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Web.Script.Serialization;

namespace MacSafari
{
    public class Link
    {
        public string Title { get; set; }
        public string Url { get; set; }
        public int Visits { get; set; }
        public DateTime Time { get; set; }
        /// <summary>Не null — это папка закладок.</summary>
        public List<Link> Children { get; set; }
    }

    public class Data
    {
        public List<Link> Favorites { get; set; } = new List<Link>();
        public List<Link> History { get; set; } = new List<Link>();
        public List<string> Pinned { get; set; } = new List<string>();
        public bool FavoritesBar { get; set; }
        public bool AlwaysTabBar { get; set; }
        public int OpenAtStart { get; set; }          // 0 — новое окно, 1 — окна прошлого сеанса
        public int NewTabs { get; set; }              // 0 — начальная страница, 1 — домашняя, 2 — пустая
        public string UserAgent { get; set; }          // пусто — Safari для Catalina
        public string Homepage { get; set; } = "https://www.apple.com/ru/";
        public int Search { get; set; }
        public string Downloads { get; set; }
        public bool NoNumberKeys { get; set; }
        public bool NoBlur { get; set; }
        public bool ExtensionButtons { get; set; }
        public Dictionary<string, TileLook> Tiles { get; set; } = new Dictionary<string, TileLook>();
        public List<string> Extensions { get; set; } = new List<string>();
        public bool MoreFavorites { get; set; }
        public bool MoreFrequent { get; set; }
        public bool HideFrequent { get; set; }
        /// <summary>Сайты, которые убрали из «Часто посещаемых».</summary>
        public List<string> HiddenFrequent { get; set; } = new List<string>();
        public List<string> Session { get; set; } = new List<string>();
    }

    static class Store
    {
        public static string Root = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "MacSafari");
        static string FilePath => Path.Combine(Root, "data.json");
        static Data data;
        static JavaScriptSerializer Json => new JavaScriptSerializer { MaxJsonLength = int.MaxValue };

        public static Data Data
        {
            get
            {
                if (data != null) return data;
                try { if (File.Exists(FilePath)) data = Json.Deserialize<Data>(File.ReadAllText(FilePath)); }
                catch { }
                if (data == null)
                {
                    data = new Data();
                    foreach (var f in new[] { "Apple|https://www.apple.com/ru/", "iCloud|https://www.icloud.com/", "Google|https://www.google.com/", "Яндекс|https://ya.ru/", "Википедия|https://ru.wikipedia.org/", "YouTube|https://www.youtube.com/" })
                        data.Favorites.Add(new Link { Title = f.Split('|')[0], Url = f.Split('|')[1] });
                }
                return data;
            }
        }

        public static void Save()
        {
            try { Directory.CreateDirectory(Root); File.WriteAllText(FilePath, Json.Serialize(Data)); }
            catch (IOException) { }
        }

        public static void Visit(string url, string title)
        {
            if (!url.StartsWith("http")) return;
            var old = Data.History.FirstOrDefault(h => h.Url == url);
            if (old != null) Data.History.Remove(old);
            Data.History.Insert(0, new Link { Url = url, Title = string.IsNullOrEmpty(title) ? url : title, Visits = (old?.Visits ?? 0) + 1, Time = DateTime.Now });
            if (Data.History.Count > 3000) Data.History.RemoveRange(3000, Data.History.Count - 3000);
        }

        static bool IsSearch(Uri u) =>
            System.Text.RegularExpressions.Regex.IsMatch(u.Query, @"[?&](q|text|query|search_query|p|wd)=") &&
            System.Text.RegularExpressions.Regex.IsMatch(u.Host + u.AbsolutePath, @"search|results|google\.|yandex\.|ya\.ru|duckduckgo|bing\.|yahoo|baidu|sorry");

        /// <summary>«Часто посещаемые»: по одной плитке на сайт, куда заходили не раз; поисковые запросы не в счёт.</summary>
        public static List<Link> Frequent(int count) =>
            Data.History.Select(h => new { Link = h, Address = Uri.TryCreate(h.Url, UriKind.Absolute, out var u) ? u : null })
                .Where(x => x.Address != null && !IsSearch(x.Address) && !Data.HiddenFrequent.Contains(x.Address.Host))
                .GroupBy(x => x.Address.Host)
                .Select(g => new { Visits = g.Sum(x => x.Link.Visits), Best = g.OrderByDescending(x => x.Link.Visits).First().Link })
                .Where(x => x.Visits >= 2).OrderByDescending(x => x.Visits).Take(count).Select(x => x.Best).ToList();

        /// <summary>Bookmarks that iCloud for Windows keeps in Microsoft Edge (read only), with folders.</summary>
        public static List<Link> EdgeBookmarks()
        {
            var list = new List<Link>();
            try
            {
                var f = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), @"Microsoft\Edge\User Data\Default\Bookmarks");
                if (!File.Exists(f)) return list;
                var roots = (Dictionary<string, object>)((Dictionary<string, object>)Json.DeserializeObject(File.ReadAllText(f)))["roots"];
                Link Walk(object node)
                {
                    if (!(node is Dictionary<string, object> d) || !d.TryGetValue("type", out var t)) return null;
                    var link = new Link { Title = d["name"] as string };
                    if ("url".Equals(t))
                    {
                        link.Url = d["url"] as string;
                        // служебные закладки Edge («Новая вкладка» и т. п.) не показываем
                        if (link.Url == null || !link.Url.StartsWith("http")) return null;
                    }
                    else if (d.TryGetValue("children", out var c) && c is object[] kids)
                    {
                        link.Children = kids.Select(Walk).Where(x => x != null).ToList();
                        if (link.Children.Count == 0) return null;
                    }
                    else return null;
                    return link;
                }
                foreach (var r in roots.Values) { var w = Walk(r); if (w != null) list.AddRange(w.Children ?? new List<Link>()); }
            }
            catch (Exception) { }
            return list;
        }

        public static IEnumerable<Link> Flat(IEnumerable<Link> links) =>
            links.SelectMany(l => l.Children == null ? new[] { l } : Flat(l.Children));

        public static readonly (string Name, string Query)[] Engines =
        {
            ("Google", "https://www.google.com/search?q="), ("Яндекс", "https://yandex.ru/search/?text="),
            ("Bing", "https://www.bing.com/search?q="), ("DuckDuckGo", "https://duckduckgo.com/?q=")
        };

        public static (string Name, string Query) Engine => Engines[Math.Max(0, Math.Min(Engines.Length - 1, Data.Search))];
    }
}
