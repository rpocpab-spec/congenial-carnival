using System;
using System.IO;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;
using System.Windows.Shell;

namespace MacSafari
{
    /// <summary>Своё название и свой значок плитки начальной страницы.</summary>
    public class TileLook
    {
        public string Title { get; set; }
        /// <summary>Имя файла картинки в папке custom.</summary>
        public string Icon { get; set; }
        /// <summary>Вместо значка — первая буква названия.</summary>
        public bool Letter { get; set; }
    }

    static class Tiles
    {
        static string Folder => Path.Combine(Store.Root, "custom");
        public static int Version;

        public static string Key(Link l) => l.Children != null ? "folder:" + l.Title : l.Url ?? "";
        static TileLook Look(Link l) => Store.Data.Tiles.TryGetValue(Key(l), out var t) ? t : null;

        public static string Title(Link l) => string.IsNullOrEmpty(Look(l)?.Title) ? l.Title : Look(l).Title;

        public static ImageSource Icon(Link l)
        {
            var file = Look(l)?.Icon;
            if (string.IsNullOrEmpty(file)) return null;
            try { return Icons.Decode(File.ReadAllBytes(Path.Combine(Folder, file))); }
            catch (IOException) { return null; }
        }

        public static bool Letter(Link l) => Look(l)?.Letter == true;

        public static void SetLetter(Link l, bool letter)
        {
            var look = Look(l) ?? new TileLook();
            look.Letter = letter;
            if (letter) look.Icon = null;
            Keep(l, look);
        }

        static void Keep(Link l, TileLook look)
        {
            if (look.Title == null && look.Icon == null && !look.Letter) Store.Data.Tiles.Remove(Key(l));
            else Store.Data.Tiles[Key(l)] = look;
            Version++;
            Store.Save();
        }

        /// <summary>picture: путь к новой картинке, "" — вернуть значок сайта, null — оставить как есть.</summary>
        public static void Set(Link l, string title, string picture)
        {
            var look = Look(l) ?? new TileLook();
            look.Title = string.IsNullOrWhiteSpace(title) || title.Trim() == l.Title ? null : title.Trim();
            if (picture != null)
            {
                look.Icon = null;
                look.Letter = false;
                if (picture.Length > 0)
                {
                    Directory.CreateDirectory(Folder);
                    look.Icon = Guid.NewGuid().ToString("N") + Path.GetExtension(picture);
                    File.Copy(picture, Path.Combine(Folder, look.Icon));
                }
            }
            Keep(l, look);
        }
    }

    /// <summary>Окошко «Изменить плитку» в стиле macOS.</summary>
    sealed class TileEditor : Window
    {
        readonly TextBox name;
        readonly Image preview = new Image { Width = 64, Height = 64 };
        string picture;

        public TileEditor(Link link, Action changed)
        {
            Title = "Изменить плитку";
            Width = 420; SizeToContent = SizeToContent.Height; ResizeMode = ResizeMode.NoResize;
            WindowStartupLocation = WindowStartupLocation.CenterScreen;
            FontFamily = Ui.Font; UseLayoutRounding = true; Background = Ui.Window_;
            RenderOptions.SetBitmapScalingMode(this, BitmapScalingMode.HighQuality);
            WindowChrome.SetWindowChrome(this, new WindowChrome { CaptionHeight = 24, ResizeBorderThickness = new Thickness(0), GlassFrameThickness = new Thickness(0, 0, 0, 1), CornerRadius = new CornerRadius(0), UseAeroCaptionButtons = false });

            var head = new Grid { Height = 24 };
            var lights = Ui.TrafficLights(this); lights.HorizontalAlignment = HorizontalAlignment.Left;
            var caption = Ui.Text(Title, 13, null, true); caption.HorizontalAlignment = HorizontalAlignment.Center;
            head.Children.Add(caption); head.Children.Add(lights);

            preview.Source = Tiles.Icon(link) ?? Icons.Get(link.Url ?? "");
            name = new TextBox { Text = Tiles.Title(link), FontSize = 13, Height = 22, Padding = new Thickness(3, 2, 3, 0) };

            var fields = new StackPanel { Margin = new Thickness(16, 0, 0, 0), Width = 290 };
            fields.Children.Add(Ui.Text("Название", 11, Ui.Secondary));
            fields.Children.Add(name);
            var pick = Ui.Button(Ui.Text("Выбрать картинку…", 13), 140, () =>
            {
                var d = new Microsoft.Win32.OpenFileDialog { Title = "Значок плитки", Filter = "Картинки|*.png;*.jpg;*.jpeg;*.ico;*.bmp;*.gif" };
                if (d.ShowDialog(this) != true) return;
                ImageSource image = null;
                try { image = Icons.Decode(File.ReadAllBytes(d.FileName)); } catch (IOException) { }
                if (image == null) return;
                picture = d.FileName;
                preview.Source = image;
            });
            var reset = Ui.Button(Ui.Text("Значок сайта", 13), 110, () => { picture = ""; preview.Source = Icons.Get(link.Url ?? ""); });
            var icons = new StackPanel { Orientation = Orientation.Horizontal, Margin = new Thickness(0, 10, 0, 0) };
            reset.Margin = new Thickness(8, 0, 0, 0);
            icons.Children.Add(pick); icons.Children.Add(reset);
            fields.Children.Add(icons);

            var top = new StackPanel { Orientation = Orientation.Horizontal, Margin = new Thickness(18, 14, 18, 0) };
            top.Children.Add(preview); top.Children.Add(fields);

            void Done()
            {
                try { Tiles.Set(link, name.Text, picture); }
                catch (Exception ex) { MessageBox.Show(this, ex.Message, "Не получилось"); return; }
                Close();
                changed();
            }
            var cancel = Ui.Button(Ui.Text("Отменить", 13), 90, Close);
            var ok = Ui.Button(Ui.Text("Готово", 13, null, true), 90, Done);
            ok.Margin = new Thickness(8, 0, 0, 0);
            var bottom = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right, Margin = new Thickness(0, 18, 18, 16) };
            bottom.Children.Add(cancel); bottom.Children.Add(ok);

            var all = new StackPanel();
            all.Children.Add(head); all.Children.Add(top); all.Children.Add(bottom);
            Content = all;
            PreviewKeyDown += (s, e) =>
            {
                if (e.Key == System.Windows.Input.Key.Enter) { e.Handled = true; Done(); }
                else if (e.Key == System.Windows.Input.Key.Escape) Close();
            };
            Loaded += (s, e) => { name.Focus(); name.SelectAll(); };
        }
    }
}
