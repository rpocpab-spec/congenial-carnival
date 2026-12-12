using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;

namespace MacExplorer
{
    class InfoWindow : Window
    {
        public InfoWindow(List<string> paths)
        {
            Width = 280; SizeToContent = SizeToContent.Height; ResizeMode = ResizeMode.NoResize;
            WindowStartupLocation = WindowStartupLocation.CenterOwner;
            FontFamily = Assets.Font; FontSize = 11; Background = new SolidColorBrush(Color.FromRgb(0xEC, 0xEC, 0xEC));
            var one = paths.Count == 1;
            var dir = one && Directory.Exists(paths[0]);
            var name = one ? Path.GetFileName(paths[0].TrimEnd('\\')) : "Объектов: " + paths.Count;
            if (name.Length == 0) name = paths[0];
            Title = "Свойства: " + name;

            var root = new StackPanel { Margin = new Thickness(12) };
            var head = new DockPanel();
            head.Children.Add(new Image { Source = Item.IconFor(paths[0], Directory.Exists(paths[0])), Width = 32, Height = 32, Margin = new Thickness(0, 0, 8, 0) });
            head.Children.Add(new TextBlock { Text = name, FontSize = 13, FontWeight = FontWeights.Bold, TextWrapping = TextWrapping.Wrap, VerticalAlignment = VerticalAlignment.Center });
            root.Children.Add(head);
            root.Children.Add(new Separator { Margin = new Thickness(0, 8, 0, 8) });

            TextBlock Row(string label, string value)
            {
                var g = new Grid { Margin = new Thickness(0, 1, 0, 1) };
                g.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(70) });
                g.ColumnDefinitions.Add(new ColumnDefinition());
                g.Children.Add(new TextBlock { Text = label + ":", TextAlignment = TextAlignment.Right, Margin = new Thickness(0, 0, 6, 0), Foreground = Brushes.DimGray });
                var v = new TextBlock { Text = value, TextWrapping = TextWrapping.Wrap };
                Grid.SetColumn(v, 1);
                g.Children.Add(v);
                root.Children.Add(g);
                return v;
            }
            Row("Тип", !one ? "Несколько объектов" : dir ? "Папка" : Item.From(new FileInfo(paths[0])).Kind);
            var size = Row("Размер", "Подсчёт…");
            Row("Где", Path.GetDirectoryName(paths[0].TrimEnd('\\')) ?? paths[0]);
            if (one)
            {
                Row("Создан", Item.FormatDate(File.GetCreationTime(paths[0])));
                Row("Изменён", Item.FormatDate(File.GetLastWriteTime(paths[0])));
            }
            Content = root;
            KeyDown += (s, e) => { if (e.Key == Key.Escape) Close(); };

            var closed = false;
            Closed += (s, e) => closed = true;
            Task.Run(() =>
            {
                long total = 0; int files = 0;
                var queue = new Queue<FileSystemInfo>(paths.Select(p => Directory.Exists(p) ? (FileSystemInfo)new DirectoryInfo(p) : new FileInfo(p)));
                while (queue.Count > 0 && !closed)
                {
                    try
                    {
                        var f = queue.Dequeue();
                        if (f is FileInfo fi) { total += fi.Length; files++; }
                        else if ((f.Attributes & FileAttributes.ReparsePoint) == 0)
                            foreach (var c in ((DirectoryInfo)f).EnumerateFileSystemInfos()) queue.Enqueue(c);
                    }
                    catch { }
                }
                Dispatcher.BeginInvoke((Action)(() => size.Text = Item.FormatSize(total) + " (" + total.ToString("N0") + " байт), файлов: " + files));
            });
        }
    }

    class PreviewWindow : Window
    {
        public PreviewWindow(Item item)
        {
            Title = item.Name; Width = 640; Height = 480; FontFamily = Assets.Font; FontSize = 13;
            WindowStartupLocation = WindowStartupLocation.CenterOwner;
            KeyDown += (s, e) => { if (e.Key == Key.Escape || e.Key == Key.Space) { e.Handled = true; Close(); } };
            var text = new[] { "txt", "md", "log", "json", "xml", "csv", "ini", "cfg", "cs", "js", "ts", "py", "html", "css", "yml", "yaml", "bat", "ps1", "h", "m", "c", "cpp" };
            if (!item.IsDir && Item.IsImage(item.Path) && Item.LoadImage(item.Path, 1280) is var img && img != null)
                Content = new Image { Source = img, Margin = new Thickness(12), StretchDirection = StretchDirection.DownOnly };
            else if (!item.IsDir && text.Contains(item.Ext))
            {
                string body;
                try
                {
                    using var r = new StreamReader(item.Path);
                    var buf = new char[100000];
                    body = new string(buf, 0, r.ReadBlock(buf, 0, buf.Length));
                }
                catch (Exception ex) { body = ex.Message; }
                Content = new TextBox { Text = body, IsReadOnly = true, IsReadOnlyCaretVisible = false, Focusable = false, BorderThickness = new Thickness(0), Padding = new Thickness(10), TextWrapping = TextWrapping.Wrap, VerticalScrollBarVisibility = ScrollBarVisibility.Auto, FontFamily = new FontFamily("Consolas") };
            }
            else
            {
                var p = new StackPanel { VerticalAlignment = VerticalAlignment.Center };
                p.Children.Add(new Image { Source = item.Icon, Width = 160, Height = 160 });
                p.Children.Add(new TextBlock { Text = item.Name, FontSize = 18, HorizontalAlignment = HorizontalAlignment.Center, Margin = new Thickness(0, 12, 0, 4) });
                p.Children.Add(new TextBlock { Text = item.Kind + (item.IsDir ? "" : " — " + item.SizeText), Foreground = Brushes.Gray, HorizontalAlignment = HorizontalAlignment.Center });
                Content = p;
            }
        }
    }
}
