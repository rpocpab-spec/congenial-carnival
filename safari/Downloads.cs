using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using Microsoft.Web.WebView2.Core;

namespace MacSafari
{
    /// <summary>Всплывающий список загрузок: ширина 320, строки 51, значок 32, шрифты 13 и 11 (из окна Safari).</summary>
    public partial class BrowserWindow
    {
        readonly List<CoreWebView2DownloadOperation> downloads = new List<CoreWebView2DownloadOperation>();
        Popup downloadsPopup;

        void OnDownload(object sender, CoreWebView2DownloadStartingEventArgs e)
        {
            e.Handled = true; // our own list instead of the Edge one
            var d = e.DownloadOperation;
            downloads.Insert(0, d);
            downloadsButton.Visibility = Visibility.Visible;
            Anim.Appear(downloadsButton, 0.35);
            d.BytesReceivedChanged += (s, a) => FillDownloads();
            d.StateChanged += (s, a) => FillDownloads();
        }

        static string Size(double b) => b >= 1e9 ? $"{b / 1e9:0.0} ГБ" : b >= 1e6 ? $"{b / 1e6:0.0} МБ" : b >= 1e3 ? $"{b / 1e3:0} КБ" : $"{b:0} байт";

        static ImageSource FileIcon(string path)
        {
            try
            {
                if (!File.Exists(path)) return null;
                using (var i = System.Drawing.Icon.ExtractAssociatedIcon(path))
                    return System.Windows.Interop.Imaging.CreateBitmapSourceFromHIcon(i.Handle, Int32Rect.Empty, BitmapSizeOptions.FromEmptyOptions());
            }
            catch (Exception) { return null; }
        }

        void FillDownloads()
        {
            if (downloadsPopup == null || !downloadsPopup.IsOpen || !(downloadsPopup.Child is Border frame)) return;
            var list = new StackPanel();
            var head = new Grid { Height = 30, Margin = new Thickness(12, 0, 8, 0) };
            var title = Ui.Text("Загрузки", 13, null, true);
            head.Children.Add(title);
            var clear = Ui.Button(Ui.Text("Очистить", 11), 66, () => { downloads.RemoveAll(x => x.State != CoreWebView2DownloadState.InProgress); FillDownloads(); });
            clear.Height = 18; clear.HorizontalAlignment = HorizontalAlignment.Right;
            head.Children.Add(clear);
            list.Children.Add(head);
            if (downloads.Count == 0)
            {
                var none = Ui.Text("Нет загрузок", 11, Ui.Secondary);
                none.HorizontalAlignment = HorizontalAlignment.Center; none.Margin = new Thickness(0, 20, 0, 24);
                list.Children.Add(none);
            }
            var rows = new StackPanel();
            foreach (var d in downloads.Take(50))
            {
                var path = d.ResultFilePath;
                var row = new DockPanel { Height = 51, Background = Brushes.Transparent };
                var icon = new Image { Width = 32, Height = 32, Margin = new Thickness(12, 0, 10, 0), Source = FileIcon(path) };
                row.Children.Add(icon);
                var find = Ui.Button(Ui.Icon("SearchMagGlassTemplate", 0.6), 20, () => Reveal(path), "Показать в Finder", true);
                DockPanel.SetDock(find, Dock.Right); find.Margin = new Thickness(6, 0, 10, 0);
                row.Children.Add(find);
                var text = new StackPanel { VerticalAlignment = VerticalAlignment.Center };
                text.Children.Add(Ui.Text(Path.GetFileName(path), 13));
                double total = d.TotalBytesToReceive ?? 0;
                if (d.State == CoreWebView2DownloadState.InProgress)
                {
                    var track = new Grid { Height = 5, Margin = new Thickness(0, 3, 0, 3) };
                    track.Children.Add(new Border { Background = Ui.Rgb(0x22000000), CornerRadius = new CornerRadius(2.5) });
                    track.Children.Add(new Border { Background = Ui.Rgb(0xFF007AFF), CornerRadius = new CornerRadius(2.5), HorizontalAlignment = HorizontalAlignment.Left, Width = total > 0 ? 220 * d.BytesReceived / total : 20 });
                    text.Children.Add(track);
                    text.Children.Add(Ui.Text(Size(d.BytesReceived) + (total > 0 ? " из " + Size(total) : ""), 11, Ui.Secondary));
                }
                else text.Children.Add(Ui.Text(d.State == CoreWebView2DownloadState.Completed ? Size(d.BytesReceived) : "Загрузка прервана", 11, Ui.Secondary));
                row.Children.Add(text);
                row.MouseLeftButtonDown += (s, e) =>
                {
                    if (e.ClickCount == 2 && d.State == CoreWebView2DownloadState.Completed)
                        try { Process.Start(new ProcessStartInfo(path) { UseShellExecute = true }); } catch (Exception) { }
                };
                rows.Children.Add(new Border { BorderBrush = Ui.Rgb(0x19000000), BorderThickness = new Thickness(0, 1, 0, 0), Child = row });
            }
            var scroll = Ui.Scroll(rows);
            scroll.MaxHeight = 269;
            list.Children.Add(scroll);
            frame.Child = list;
        }

        /// <summary>Где лежит наш Finder (MacExplorer): из реестра, из запущенных программ или рядом с Safari.</summary>
        internal static string FinderPath()
        {
            foreach (var key in new[] { @"Software\Classes\Directory\shell\MacExplorer\command", @"Software\Classes\CompressedFolder\shell\open\command" })
                using (var k = Microsoft.Win32.Registry.CurrentUser.OpenSubKey(key))
                {
                    var command = k?.GetValue("") as string;
                    if (command == null || !command.StartsWith("\"")) continue;
                    var exe = command.Substring(1, Math.Max(0, command.IndexOf('"', 1) - 1));
                    if (exe.EndsWith("MacExplorer.exe", StringComparison.OrdinalIgnoreCase) && File.Exists(exe)) return exe;
                }
            foreach (var p in Process.GetProcessesByName("MacExplorer"))
                try { return p.MainModule.FileName; } catch (Exception) { }
            var near = Path.GetFullPath(Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "..", "MacExplorer", "MacExplorer.exe"));
            return File.Exists(near) ? near : null;
        }

        /// <summary>Открывает папку загрузки в нашем Finder и выделяет файл.</summary>
        static void Reveal(string path)
        {
            try
            {
                var finder = FinderPath();
                var folder = Path.GetDirectoryName(path);
                // обратная косая черта перед кавычкой съела бы её, поэтому у корня диска убираем кавычки
                if (finder != null) Process.Start(finder, (folder.EndsWith("\\") ? folder : "\"" + folder + "\"") + " \"" + path + "\"");
                else Process.Start("explorer.exe", "/select,\"" + path + "\"");
            }
            catch (Exception) { }
        }

        internal void ClosePopups() { if (downloadsPopup != null) downloadsPopup.IsOpen = false; }

        internal void ShowDownloads()
        {
            downloadsPopup = Popover(downloadsButton.Visibility == Visibility.Visible ? (UIElement)downloadsButton : share, 320);
            downloadsPopup.IsOpen = true;
            FillDownloads();
        }

        /// <summary>Всплывающее окошко, которое «вырастает» из-под кнопки.</summary>
        Popup Popover(UIElement under, double width)
        {
            var frame = new Border { Width = width, Background = Ui.Rgb(0xF7ECECEC), CornerRadius = new CornerRadius(6), BorderBrush = Ui.Rgb(0x40000000), BorderThickness = new Thickness(0.5), Margin = new Thickness(14, 2, 14, 20),
                Effect = new System.Windows.Media.Effects.DropShadowEffect { Opacity = 0.3, BlurRadius = 18, ShadowDepth = 5, Direction = 270 } };
            var p = new Popup { PlacementTarget = under, Placement = PlacementMode.Bottom, StaysOpen = false, AllowsTransparency = true, Child = frame, HorizontalOffset = -14 };
            p.Opened += (s, e) => Anim.Appear(frame, 0.15);
            return p;
        }
    }
}
