using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.IO;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Media;
using System.Windows.Media.Imaging;

namespace MacExplorer
{
    public class Item : INotifyPropertyChanged
    {
        public event PropertyChangedEventHandler PropertyChanged;
        void Raise(string n) => PropertyChanged?.Invoke(this, new PropertyChangedEventArgs(n));

        public string Path { get; private set; }
        public string Name { get; private set; }
        public bool IsDir { get; private set; }
        public long Size { get; private set; }
        public DateTime Modified { get; private set; }

        public bool IsHidden { get; private set; }
        public int Depth { get; set; }
        public double Indent => Depth * 18;
        bool open;
        public bool IsExpanded { get => open; set { open = value; Raise(nameof(IsExpanded)); } }
        int tag = -1;
        public int Tag { get => tag; set { tag = value; Raise(nameof(TagBrush)); Raise(nameof(TagVisibility)); } }
        public Brush TagBrush => MainWindow.TagBrushFor(tag);
        public System.Windows.Visibility TagVisibility => tag < 0 ? System.Windows.Visibility.Collapsed : System.Windows.Visibility.Visible;
        double dim = 1;
        public double Dim { get => dim; set { dim = value; Raise(nameof(Dim)); } }

        ImageSource icon;
        bool thumbAsked;
        public ImageSource Icon
        {
            get
            {
                if (icon == null) icon = IconFor(Path, IsDir);
                AskThumb();
                return icon;
            }
        }

        ImageSource small;
        /// <summary>Значок 16 точек для списка и колонок.</summary>
        public ImageSource SmallIcon
        {
            get
            {
                if (thumb != null) return thumb;
                if (small == null) small = IconFor(Path, IsDir, 16);
                AskThumb();
                return small;
            }
        }

        ImageSource thumb;
        void AskThumb()
        {
            if (!thumbAsked && !IsDir && IsImage(Path)) { thumbAsked = true; LoadThumb(); }
        }

        bool editing;
        public bool IsEditing { get => editing; set { editing = value; Raise(nameof(IsEditing)); } }
        string editName;
        public string EditName { get => editName; set { editName = value; Raise(nameof(EditName)); } }

        public string DateText => FormatDate(Modified);
        public string SizeText => IsDir ? "--" : FormatSize(Size);
        public string Kind => IsDir ? "Папка"
            : IsImage(Path) ? "Изображение " + Ext.ToUpperInvariant()
            : Ext == "exe" ? "Приложение"
            : Ext == "" ? "Документ" : "Документ " + Ext.ToUpperInvariant();
        public string Ext => System.IO.Path.GetExtension(Path).TrimStart('.').ToLowerInvariant();

        /// <summary>Объект корзины: лежит под служебным именем, показывается под прежним.</summary>
        public static Item Deleted(string path, string name, bool dir, long size, DateTime when) =>
            new Item { Path = path, Name = name, IsDir = dir, Size = dir ? 0 : size, Modified = when };

        public static Item From(FileSystemInfo f)
        {
            var dir = (f.Attributes & FileAttributes.Directory) != 0;
            return new Item { IsHidden = (f.Attributes & FileAttributes.Hidden) != 0, Path = f.FullName, Name = f.Name, IsDir = dir, Size = dir ? 0 : ((FileInfo)f).Length, Modified = f.LastWriteTime };
        }

        public static bool IsImage(string p)
        {
            var e = System.IO.Path.GetExtension(p).ToLowerInvariant();
            return e == ".png" || e == ".jpg" || e == ".jpeg" || e == ".gif" || e == ".bmp" || e == ".tif" || e == ".tiff";
        }

        static readonly SemaphoreSlim gate = new SemaphoreSlim(3);
        async void LoadThumb()
        {
            await gate.WaitAsync();
            try
            {
                var bmp = await Task.Run(() => LoadImage(Path, 128));
                if (bmp != null) { icon = thumb = bmp; Raise(nameof(Icon)); Raise(nameof(SmallIcon)); }
            }
            finally { gate.Release(); }
        }

        public static BitmapImage LoadImage(string path, int width)
        {
            try
            {
                using var s = File.Open(path, FileMode.Open, FileAccess.Read, FileShare.ReadWrite | FileShare.Delete);
                var b = new BitmapImage();
                b.BeginInit();
                b.CacheOption = BitmapCacheOption.OnLoad;
                b.DecodePixelWidth = width;
                b.StreamSource = s;
                b.EndInit();
                b.Freeze();
                return b;
            }
            catch { return null; }
        }

        static bool Same(string a, Environment.SpecialFolder f) =>
            string.Equals(a.TrimEnd('\\'), Environment.GetFolderPath(f), StringComparison.OrdinalIgnoreCase);

        public static ImageSource IconFor(string path, bool dir, double pt = 64)
        {
            if (!dir)
            {
                var e = System.IO.Path.GetExtension(path).ToLowerInvariant();
                var n = e == ".exe" ? "GenericApplicationIcon" : e == ".url" ? "GenericURLIcon"
                    : e == ".ttf" || e == ".otf" ? "GenericFontIcon" : "GenericDocumentIcon";
                return Assets.Find(n, pt) ?? Assets.Icon("GenericDocumentIcon", "file", pt);
            }
            var name = "GenericFolderIcon";
            var profile = Environment.GetFolderPath(Environment.SpecialFolder.UserProfile);
            if (path.Length <= 3) return Assets.Icon("SidebarInternalDisk", "disk", pt);
            if (Same(path, Environment.SpecialFolder.UserProfile)) name = "HomeFolderIcon";
            else if (Same(path, Environment.SpecialFolder.DesktopDirectory)) name = "DesktopFolderIcon";
            else if (Same(path, Environment.SpecialFolder.MyDocuments)) name = "DocumentsFolderIcon";
            else if (Same(path, Environment.SpecialFolder.MyPictures)) name = "PicturesFolderIcon";
            else if (Same(path, Environment.SpecialFolder.MyMusic)) name = "MusicFolderIcon";
            else if (Same(path, Environment.SpecialFolder.MyVideos)) name = "MovieFolderIcon";
            else if (Same(path, Environment.SpecialFolder.ProgramFiles)) name = "ApplicationsFolderIcon";
            else if (Same(path, Environment.SpecialFolder.Windows)) name = "SystemFolderIcon";
            else if (string.Equals(path, System.IO.Path.Combine(profile, "Downloads"), StringComparison.OrdinalIgnoreCase)) name = "DownloadsFolder";
            return Assets.Find(name, pt) ?? Assets.Icon("GenericFolderIcon", "folder", pt);
        }

        public static string FormatSize(long b)
        {
            if (b < 1000) return b + " Б";
            double v = b;
            string[] u = { "КБ", "МБ", "ГБ", "ТБ" };
            int i = -1;
            do { v /= 1000; i++; } while (v >= 999.5 && i < 3);
            return v.ToString(i == 0 ? "0" : "0.#") + " " + u[i];
        }

        public static string FormatDate(DateTime d)
        {
            var t = d.ToString("HH:mm");
            if (d.Date == DateTime.Today) return "Сегодня, " + t;
            if (d.Date == DateTime.Today.AddDays(-1)) return "Вчера, " + t;
            return d.ToString("d MMM yyyy 'г.,' HH:mm", System.Globalization.CultureInfo.GetCultureInfo("ru-RU"));
        }

        public static List<Item> List(string dir, bool hidden)
        {
            return new DirectoryInfo(dir).EnumerateFileSystemInfos()
                .Where(f => hidden || (f.Attributes & (FileAttributes.Hidden | FileAttributes.System)) == 0 && !f.Name.StartsWith("."))
                .Select(From).ToList();
        }

        public static List<Item> Search(string root, string query, bool hidden, CancellationToken ct)
        {
            var found = new List<Item>();
            var queue = new Queue<string>();
            queue.Enqueue(root);
            while (queue.Count > 0 && found.Count < 1000 && !ct.IsCancellationRequested)
            {
                try
                {
                    foreach (var i in List(queue.Dequeue(), hidden))
                    {
                        if (i.Name.IndexOf(query, StringComparison.CurrentCultureIgnoreCase) >= 0) found.Add(i);
                        if (i.IsDir && (File.GetAttributes(i.Path) & FileAttributes.ReparsePoint) == 0) queue.Enqueue(i.Path);
                    }
                }
                catch { }
            }
            return found;
        }
    }
}
