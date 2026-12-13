using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;

namespace MacExplorer
{
    class Settings
    {
        public int View = 1;
        public bool Hidden;
        public double SidebarWidth = 238;
        public bool PathBar;
        public int SidebarSize = 2;
        public Dictionary<string, int> Tags = new Dictionary<string, int>(StringComparer.OrdinalIgnoreCase);
        public List<string> Favorites = new List<string>();

        static string Dir => Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.ApplicationData), "MacExplorer");
        static string FilePath => Path.Combine(Dir, "settings.txt");

        public static Settings Load()
        {
            var s = new Settings();
            try
            {
                foreach (var line in File.ReadAllLines(FilePath))
                {
                    var p = line.Split(new[] { '=' }, 2);
                    if (p.Length != 2) continue;
                    if (p[0] == "view") s.View = Math.Max(0, Math.Min(3, int.Parse(p[1])));
                    if (p[0] == "hidden") s.Hidden = p[1] == "True";
                    if (p[0] == "sidebar2") s.SidebarWidth = double.Parse(p[1], CultureInfo.InvariantCulture);
                    if (p[0] == "fav") s.Favorites.Add(p[1]);
                    if (p[0] == "path") s.PathBar = p[1] == "True";
                    if (p[0] == "sidesize") s.SidebarSize = Math.Max(0, Math.Min(2, int.Parse(p[1])));
                    if (p[0] == "tag" && p[1].IndexOf('|') > 0) s.Tags[p[1].Substring(p[1].IndexOf('|') + 1)] = int.Parse(p[1].Substring(0, p[1].IndexOf('|')));
                }
            }
            catch { }
            return s;
        }

        public void Save()
        {
            try
            {
                Directory.CreateDirectory(Dir);
                File.WriteAllLines(FilePath, new[] { "view=" + View, "sidesize=" + SidebarSize, "path=" + PathBar, "hidden=" + Hidden, "sidebar2=" + SidebarWidth.ToString(CultureInfo.InvariantCulture) }
                    .Concat(Favorites.Distinct().Select(f => "fav=" + f)).Concat(Tags.Select(p => "tag=" + p.Value + "|" + p.Key)));
            }
            catch { }
        }
    }
}
