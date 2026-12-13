using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Security.Principal;
using System.Text;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;

namespace MacExplorer
{
    /// <summary>
    /// Корзина Windows. Удалённый файл лежит в $Recycle.Bin как $R…, а рядом $I… хранит, откуда и когда его удалили.
    /// </summary>
    static class Bin
    {
        public const string Path = "shell:trash";
        static readonly Dictionary<string, (string Original, string Info)> known = new Dictionary<string, (string, string)>(StringComparer.OrdinalIgnoreCase);

        [DllImport("shell32.dll", CharSet = CharSet.Unicode)] static extern int SHEmptyRecycleBin(IntPtr owner, string root, int flags);

        static IEnumerable<string> Folders()
        {
            var sid = WindowsIdentity.GetCurrent().User.Value;
            foreach (var d in DriveInfo.GetDrives())
                if (d.IsReady && d.DriveType != DriveType.Network) yield return System.IO.Path.Combine(d.Name, "$Recycle.Bin", sid);
        }

        public static List<Item> List(string query)
        {
            var found = new List<Item>();
            lock (known)
            {
                known.Clear();
                foreach (var folder in Folders())
                {
                    string[] infos;
                    try { infos = Directory.GetFiles(folder, "$I*"); }
                    catch { continue; }
                    foreach (var info in infos)
                    {
                        try
                        {
                            var data = File.ReadAllBytes(info);
                            long version = BitConverter.ToInt64(data, 0), size = BitConverter.ToInt64(data, 8);
                            var deleted = DateTime.FromFileTime(BitConverter.ToInt64(data, 16));
                            var original = (version == 2 ? Encoding.Unicode.GetString(data, 28, BitConverter.ToInt32(data, 24) * 2) : Encoding.Unicode.GetString(data, 24, 520)).Split('\0')[0];
                            var real = System.IO.Path.Combine(folder, "$R" + System.IO.Path.GetFileName(info).Substring(2));
                            bool dir = Directory.Exists(real);
                            if (!dir && !File.Exists(real)) continue;
                            var name = System.IO.Path.GetFileName(original);
                            if (query.Length > 0 && name.IndexOf(query, StringComparison.CurrentCultureIgnoreCase) < 0) continue;
                            known[real] = (original, info);
                            found.Add(Item.Deleted(real, name, dir, size, deleted));
                        }
                        catch { }   // чужая или повреждённая запись
                    }
                }
            }
            return found;
        }

        /// <summary>Возвращает на прежнее место; если там уже есть такой же, кладёт рядом копией.</summary>
        public static void Restore(IEnumerable<string> paths)
        {
            foreach (var real in paths.ToList())
            {
                (string Original, string Info) entry;
                lock (known) if (!known.TryGetValue(real, out entry)) continue;
                var parent = System.IO.Path.GetDirectoryName(entry.Original);
                Directory.CreateDirectory(parent);
                bool dir = Directory.Exists(real);
                var to = FileOps.FreeName(parent, System.IO.Path.GetFileName(entry.Original), dir);
                if (dir) Directory.Move(real, to); else File.Move(real, to);
                File.Delete(entry.Info);
            }
        }

        public static void Delete(IEnumerable<string> paths)
        {
            foreach (var real in paths.ToList())
            {
                (string Original, string Info) entry;
                lock (known) if (!known.TryGetValue(real, out entry)) continue;
                if (Directory.Exists(real)) Remove(new DirectoryInfo(real));
                else { File.SetAttributes(real, FileAttributes.Normal); File.Delete(real); }
                File.Delete(entry.Info);
            }
        }

        static void Remove(DirectoryInfo d)
        {
            // ссылку на папку удаляем саму, не заходя внутрь
            if ((d.Attributes & FileAttributes.ReparsePoint) == 0)
            {
                foreach (var sub in d.GetDirectories()) Remove(sub);
                foreach (var f in d.GetFiles()) { f.Attributes = FileAttributes.Normal; f.Delete(); }
            }
            d.Attributes = FileAttributes.Normal;
            d.Delete();
        }

        public static void Empty() => SHEmptyRecycleBin(IntPtr.Zero, null, 7);   // без вопроса, окна и звука: спросили сами
    }

    public partial class MainWindow
    {
        Border trashBar;
        Button emptyButton;
        bool InTrash => Folder == Bin.Path;

        // полоса «Корзина … Очистить» под панелью инструментов, как в Catalina
        void TrashChrome()
        {
            if (trashBar == null)
            {
                if (!InTrash) return;
                var row = new DockPanel { Margin = new Thickness(12, 0, 8, 0), LastChildFill = false };
                var label = new TextBlock { Text = "Корзина", FontSize = 11, FontWeight = FontWeights.SemiBold, VerticalAlignment = VerticalAlignment.Center };
                emptyButton = MacButton("Очистить", 80);
                emptyButton.Height = 19;
                emptyButton.FontSize = 11;
                emptyButton.VerticalAlignment = VerticalAlignment.Center;
                emptyButton.Click += (s, e) => Try(EmptyTrash);
                DockPanel.SetDock(label, Dock.Left);
                DockPanel.SetDock(emptyButton, Dock.Right);
                row.Children.Add(label);
                row.Children.Add(emptyButton);
                trashBar = new Border { Height = 26, Child = row, Background = new SolidColorBrush(Color.FromRgb(0xF6, 0xF6, 0xF6)), BorderBrush = new SolidColorBrush(Color.FromRgb(0xD4, 0xD4, 0xD4)), BorderThickness = new Thickness(0, 0, 0, 1) };
                DockPanel.SetDock(trashBar, Dock.Top);
                Root.Children.Insert(Root.Children.IndexOf(Toolbar) + 1, trashBar);
                Activated += (s, e) => { if (InTrash) Reload(); };
            }
            trashBar.Visibility = InTrash ? Visibility.Visible : Visibility.Collapsed;
        }

        void EmptyTrash()
        {
            if (!Confirm("Вы действительно хотите окончательно стереть объекты в Корзине?", "Это действие нельзя отменить.", "Очистить Корзину")) return;
            Bin.Empty();
            Reload();
        }

        void DeleteForever()
        {
            var sel = Selected();
            if (sel.Count == 0) return;
            var what = sel.Count == 1 ? "«" + sel[0].Name + "»" : "выбранные объекты (" + sel.Count + ")";
            if (!Confirm("Вы действительно хотите удалить " + what + "?", "Объекты будут удалены сразу. Это действие нельзя отменить.", "Удалить")) return;
            Bin.Delete(sel.Select(i => i.Path));
            Reload();
        }

        void PutBack()
        {
            Bin.Restore(Selected().Select(i => i.Path));
            Reload();
        }

        bool Confirm(string title, string text, string yes) =>
            MessageBoxMac.Ask(this, title, text, yes);

        ContextMenu TrashContext()
        {
            var m = new ContextMenu();
            var sel = Selected();
            if (sel.Count > 0)
            {
                m.Items.Add(Entry("Положить на место", PutBack));
                m.Items.Add(Entry("Удалить немедленно…", DeleteForever, "Delete"));
                m.Items.Add(new Separator());
                m.Items.Add(Entry("Быстрый просмотр", QuickLook, "Пробел"));
                m.Items.Add(Entry("Свойства", ShowInfo, "Ctrl+I"));
                m.Items.Add(new Separator());
            }
            m.Items.Add(Entry("Очистить Корзину", EmptyTrash, null, false, Items.Count > 0));
            return m;
        }
    }

    /// <summary>Вопрос с двумя кнопками в том же виде, что и остальные окна программы.</summary>
    static class MessageBoxMac
    {
        public static bool Ask(Window owner, string title, string text, string yes)
        {
            var panel = new StackPanel { Margin = new Thickness(20) };
            panel.Children.Add(new TextBlock { Text = title, FontWeight = FontWeights.Bold, FontSize = 13, TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0, 0, 0, 6) });
            panel.Children.Add(new TextBlock { Text = text, FontSize = 11, TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0, 0, 0, 16) });
            var no = MainWindow.MacButton("Отменить", 80);
            var ok = MainWindow.MacButton(yes, 130, true);
            no.IsCancel = true;
            ok.IsDefault = true;
            no.Margin = new Thickness(0, 0, 8, 0);
            var buttons = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right };
            buttons.Children.Add(no);
            buttons.Children.Add(ok);
            panel.Children.Add(buttons);
            var d = new Window
            {
                WindowStyle = WindowStyle.None, ResizeMode = ResizeMode.NoResize, ShowInTaskbar = false, Width = 420, SizeToContent = SizeToContent.Height,
                FontFamily = Assets.Font, WindowStartupLocation = WindowStartupLocation.CenterOwner, Owner = owner,
                Content = new Border { Child = panel, Background = new SolidColorBrush(Color.FromRgb(0xEC, 0xEC, 0xEC)), BorderBrush = new SolidColorBrush(Color.FromRgb(0xB0, 0xB0, 0xB0)), BorderThickness = new Thickness(1) }
            };
            no.Click += (s, e) => d.DialogResult = false;
            ok.Click += (s, e) => d.DialogResult = true;
            return d.ShowDialog() == true;
        }
    }
}
