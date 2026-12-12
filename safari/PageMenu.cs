using System;
using System.Collections.Generic;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Threading;
using Microsoft.Web.WebView2.Core;

namespace MacSafari
{
    /// <summary>Меню по правой кнопке на странице — в стиле macOS и с названиями из Safari, а не меню Edge.</summary>
    public partial class BrowserWindow
    {
        static readonly Dictionary<string, string> menuNames = new Dictionary<string, string>
        {
            ["back"] = "Назад", ["forward"] = "Вперед", ["reload"] = "Перезагрузить страницу", ["saveAs"] = "Сохранить страницу как…", ["print"] = "Напечатать страницу…",
            ["openLinkInNewWindow"] = "Открыть ссылку в новой вкладке", ["copyLinkLocation"] = "Скопировать ссылку", ["saveLinkAs"] = "Загрузить связанный файл как…",
            ["copyImage"] = "Скопировать изображение", ["copyImageLocation"] = "Скопировать адрес изображения", ["saveImageAs"] = "Сохранить изображение как…",
            ["undo"] = "Отменить", ["redo"] = "Повторить", ["cut"] = "Вырезать", ["copy"] = "Скопировать", ["paste"] = "Вставить", ["pasteAndMatchStyle"] = "Вставить и согласовать стиль",
            ["selectAll"] = "Выбрать все", ["copyVideoLocation"] = "Скопировать адрес видео", ["saveMediaAs"] = "Загрузить видео как…", ["pictureInPicture"] = "Войти в режим «Картинка в картинке»"
        };

        void OnPageMenu(object sender, CoreWebView2ContextMenuRequestedEventArgs e)
        {
            var items = new List<(string, Action)?>();
            bool gap = false;
            foreach (var i in e.MenuItems)
            {
                if (i.Kind == CoreWebView2ContextMenuItemKind.Separator) { gap = items.Count > 0; continue; }
                if (!menuNames.TryGetValue(i.Name, out var name)) continue;
                if (gap) { items.Add(null); gap = false; }
                var id = i.CommandId;
                items.Add((name, i.IsEnabled ? () => e.SelectedCommandId = id : (Action)null));
            }
            if (items.Count == 0) return;
            e.Handled = true;
            var deferral = e.GetDeferral();
            var menu = Ui.Menu(items.ToArray());
            menu.Placement = PlacementMode.MousePoint;
            menu.Closed += (s, a) => Dispatcher.BeginInvoke(DispatcherPriority.Background, new Action(() => { try { deferral.Complete(); } catch (Exception) { } }));
            menu.IsOpen = true;
        }
    }
}
