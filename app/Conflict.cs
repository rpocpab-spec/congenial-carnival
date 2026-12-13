using System;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;

namespace MacExplorer
{
    enum Clash { Stop, KeepBoth, Replace, Skip, Merge }

    /// <summary>Вопрос «такой объект уже есть» в том виде, в каком его задаёт Finder в Catalina.</summary>
    static class ConflictDialog
    {
        public static (Clash Choice, bool All) Ask(string source, string name, bool many, bool canMerge, bool move)
        {
            var d = Build(source, name, many, canMerge, move, out var answer);
            d.ShowDialog();
            return answer();
        }

        public static Window Build(string source, string name, bool many, bool canMerge, bool move, out Func<(Clash, bool)> answer)
        {
            var choice = Clash.Stop;
            var all = new CheckBox { Content = "Применить ко всем", FontSize = 12, Margin = new Thickness(0, 0, 0, 14), Visibility = many ? Visibility.Visible : Visibility.Collapsed };
            var d = new Window
            {
                WindowStyle = WindowStyle.None, ResizeMode = ResizeMode.NoResize, ShowInTaskbar = false, Width = 500, SizeToContent = SizeToContent.Height,
                FontFamily = Assets.Font, Title = "Копирование"
            };

            var text = new StackPanel();
            text.Children.Add(new TextBlock { Text = "Объект с именем «" + name + "» уже существует в этом местоположении.", FontWeight = FontWeights.Bold, FontSize = 13, TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0, 0, 0, 8) });
            text.Children.Add(new TextBlock { Text = "Заменить его объектом, который Вы " + (move ? "перемещаете" : "копируете") + "?", FontSize = 11, TextWrapping = TextWrapping.Wrap, Margin = new Thickness(0, 0, 0, 12) });
            text.Children.Add(all);

            var top = new DockPanel();
            var icon = new Image { Source = Item.IconFor(source, System.IO.Directory.Exists(source), 64), Width = 64, Height = 64, Margin = new Thickness(0, 0, 16, 0), VerticalAlignment = VerticalAlignment.Top };
            DockPanel.SetDock(icon, Dock.Left);
            top.Children.Add(icon);
            top.Children.Add(text);

            Button Make(string title, Clash result, double width, bool primary = false)
            {
                var b = MainWindow.MacButton(title, width, primary);
                b.Margin = new Thickness(8, 0, 0, 0);
                b.Click += (s, e) => { choice = result; d.Close(); };
                return b;
            }
            var right = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right };
            if (canMerge) right.Children.Add(Make("Объединить", Clash.Merge, 96));
            var keep = Make("Оставить оба", Clash.KeepBoth, 108, true);
            keep.IsDefault = true;
            var stop = Make("Стоп", Clash.Stop, 72);
            stop.IsCancel = true;
            right.Children.Add(keep);
            right.Children.Add(stop);
            right.Children.Add(Make("Заменить", Clash.Replace, 90));
            var buttons = new DockPanel { LastChildFill = false, Margin = new Thickness(0, 4, 0, 0) };
            DockPanel.SetDock(right, Dock.Right);
            buttons.Children.Add(right);
            if (many)
            {
                var skip = Make("Пропустить", Clash.Skip, 94);
                skip.Margin = new Thickness(0);
                DockPanel.SetDock(skip, Dock.Left);
                buttons.Children.Add(skip);
            }

            var panel = new StackPanel { Margin = new Thickness(20) };
            panel.Children.Add(top);
            panel.Children.Add(buttons);
            d.Content = new Border { Child = panel, Background = new SolidColorBrush(Color.FromRgb(0xEC, 0xEC, 0xEC)), BorderBrush = new SolidColorBrush(Color.FromRgb(0xB0, 0xB0, 0xB0)), BorderThickness = new Thickness(1) };

            Window owner = null;
            foreach (Window w in Application.Current.Windows)
                if (w is MainWindow && w.IsVisible && (owner == null || w.IsActive)) owner = w;
            if (owner != null) { d.Owner = owner; d.WindowStartupLocation = WindowStartupLocation.CenterOwner; }
            else d.WindowStartupLocation = WindowStartupLocation.CenterScreen;

            answer = () => (choice, all.IsChecked == true);
            return d;
        }
    }
}
