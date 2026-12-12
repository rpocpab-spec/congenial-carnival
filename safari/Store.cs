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
    }

    public class Data
    {
        public List<Link> Favorites { get; set; } = new List<Link>();
        public List<Link> History { get; set; } = new List<Link>();
        public List<string> Pinned { get; set; } = new List<string>();
        public bool FavoritesBar { get; set; }
        public bool AlwaysTabBar { get; set; }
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

        /// <summary>Bookmarks that iCloud for Windows keeps in Microsoft Edge (read only).</summary>
        public static List<Link> EdgeBookmarks()
        {
            var list = new List<Link>();
            try
            {
                var f = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), @"Microsoft\Edge\User Data\Default\Bookmarks");
                if (!File.Exists(f)) return list;
                var roots = (Dictionary<string, object>)((Dictionary<string, object>)Json.DeserializeObject(File.ReadAllText(f)))["roots"];
                void Walk(object node)
                {
                    if (!(node is Dictionary<string, object> d)) return;
                    if (d.TryGetValue("type", out var t) && "url".Equals(t)) list.Add(new Link { Title = d["name"] as string, Url = d["url"] as string });
                    if (d.TryGetValue("children", out var c) && c is object[] kids) foreach (var k in kids) Walk(k);
                }
                foreach (var r in roots.Values) Walk(r);
            }
            catch (Exception) { }
            return list;
        }
    }
}
