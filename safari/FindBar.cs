using System;
using System.Web.Script.Serialization;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;

namespace MacSafari
{
    /// <summary>Поиск по странице: полоса высотой 31 — счётчик, стрелки, поле 143 и «Готово», как в Safari.</summary>
    public partial class BrowserWindow
    {
        Border findBar;
        TextBox findText;
        TextBlock findCount;

        Border BuildFindBar()
        {
            var row = new StackPanel { Orientation = Orientation.Horizontal, HorizontalAlignment = HorizontalAlignment.Right, Margin = new Thickness(0, 0, 8, 0) };
            findCount = Ui.Text("", 11, Ui.Secondary);
            findCount.Margin = new Thickness(0, 0, 9, 0);
            var prev = Ui.Button(Ui.Icon("GoLeft", 0.65), 22, () => Find(true)); prev.Height = 20;
            var next = Ui.Button(Ui.Icon("GoRight", 0.65), 22, () => Find(false)); next.Height = 20; next.Margin = new Thickness(1, 0, 7, 0);
            findText = new TextBox { Width = 141, FontSize = 11, BorderThickness = new Thickness(0), Background = Brushes.Transparent, VerticalAlignment = VerticalAlignment.Center, Margin = new Thickness(18, 0, 2, 0) };
            var box = new Grid { Width = 161, Height = 20 };
            box.Children.Add(new Slice("field_n"));
            var glass = Ui.Icon("SearchMagGlassTemplate", 0.45); glass.HorizontalAlignment = HorizontalAlignment.Left; glass.Margin = new Thickness(5, 0, 0, 0);
            box.Children.Add(glass); box.Children.Add(findText);
            var done = Ui.Button(Ui.Text("Готово", 11), 46, HideFind); done.Height = 20; done.Margin = new Thickness(8, 0, 0, 0);
            row.Children.Add(findCount); row.Children.Add(prev); row.Children.Add(next); row.Children.Add(box); row.Children.Add(done);
            findText.TextChanged += (s, e) => { current?.Core?.ExecuteScriptAsync("getSelection().removeAllRanges()"); Find(false); };
            findText.PreviewKeyDown += (s, e) =>
            {
                if (e.Key == Key.Enter) { e.Handled = true; Find((Keyboard.Modifiers & ModifierKeys.Shift) != 0); }
                else if (e.Key == Key.Escape) { e.Handled = true; HideFind(); }
            };
            findBar = new Border { Height = 0, ClipToBounds = true, Child = row, Background = Ui.Window_, BorderBrush = Ui.Rgb(0xFFB8B8B8), BorderThickness = new Thickness(0, 0, 0, 1), Visibility = Visibility.Collapsed };
            return findBar;
        }

        internal void ShowFind()
        {
            if (current.StartPage) return;
            if (findBar.Visibility != Visibility.Visible) { findBar.Visibility = Visibility.Visible; Anim.To(findBar, HeightProperty, 31, 0.15, null, null, 0); }
            Activate();
            findText.Focus(); Keyboard.Focus(findText);
            findText.SelectAll();
        }

        internal void HideFind()
        {
            if (findBar.Visibility != Visibility.Visible) return;
            Anim.To(findBar, HeightProperty, 0, 0.15, null, () => findBar.Visibility = Visibility.Collapsed);
            current?.Core?.ExecuteScriptAsync("getSelection().removeAllRanges()");
            current?.View.Focus();
        }

        async void Find(bool back)
        {
            var core = current?.Core;
            if (core == null || findText.Text.Length == 0) { findCount.Text = ""; return; }
            var q = new JavaScriptSerializer().Serialize(findText.Text);
            var n = await core.ExecuteScriptAsync("(function(q){var t=document.body?document.body.innerText.toLowerCase():'',n=0,i=0;q=q.toLowerCase();while((i=t.indexOf(q,i))>=0){n++;i+=q.length}" +
                "if(n)window.find(q,false," + (back ? "true" : "false") + ",true);return n})(" + q + ")");
            findCount.Text = n == "0" ? "Не найдено" : "Совпадений: " + n;
        }
    }
}
