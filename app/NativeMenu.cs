using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Interop;
using System.Windows.Threading;

namespace MacExplorer
{
    /// <summary>
    /// Обычное меню Windows. В самом окне его не видно (рамку рисуем сами), но программы с общей
    /// верхней строкой меню (MyDockFinder) читают именно его и присылают назад WM_COMMAND.
    /// </summary>
    public partial class MainWindow
    {
        [DllImport("user32.dll")] static extern IntPtr CreateMenu();
        [DllImport("user32.dll")] static extern IntPtr CreatePopupMenu();
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern bool AppendMenu(IntPtr menu, int flags, IntPtr id, string text);
        [DllImport("user32.dll")] static extern bool SetMenu(IntPtr hwnd, IntPtr menu);
        [DllImport("user32.dll")] static extern int CheckMenuItem(IntPtr menu, int id, int flags);

        const int FirstId = 0x200;
        readonly List<(Action Run, Func<bool> Checked)> commands = new List<(Action, Func<bool>)>();
        IntPtr menuBar;
        /// <summary>Меню нужно только верхней панели MyDockFinder, внутри окна Windows его рисовать не должна.</summary>
        internal static bool HideMenuPaint = true;

        void BuildNativeMenu(IntPtr hwnd)
        {
            menuBar = CreateMenu();

            void Menu(string title, params (string Text, Action Run, Func<bool> Checked)?[] items)
            {
                var popup = CreatePopupMenu();
                foreach (var i in items)
                {
                    if (i == null) { AppendMenu(popup, 0x800, IntPtr.Zero, null); continue; }
                    AppendMenu(popup, 0, (IntPtr)(FirstId + commands.Count), i.Value.Text);
                    commands.Add((i.Value.Run, i.Value.Checked));
                }
                AppendMenu(menuBar, 0x10, popup, title);
            }

            (string, Action, Func<bool>)? Item_(string text, Action run, Func<bool> isChecked = null) => (text, run, isChecked);
            void OnSelection(Action a) { if (Selected().Count > 0) a(); }
            void GoTo(Environment.SpecialFolder f) => Open(Environment.GetFolderPath(f));

            Menu("Файл",
                Item_("Новое окно\tCtrl+N", () => new MainWindow(Folder).Show()),
                Item_("Новая папка\tCtrl+Shift+N", NewFolder),
                Item_("Открыть\tCtrl+O", OpenSelected),
                null,
                Item_("Быстрый просмотр\tПробел", QuickLook),
                Item_("Свойства\tCtrl+I", ShowInfo),
                Item_("Переименовать\tEnter", BeginRename),
                Item_("Дублировать\tCtrl+D", () => OnSelection(Duplicate)),
                Item_("Переместить в корзину\tDelete", () => OnSelection(Trash)),
                null,
                Item_("Закрыть окно\tCtrl+W", Close));
            Menu("Правка",
                Item_("Вырезать\tCtrl+X", () => OnSelection(() => Copy(true))),
                Item_("Скопировать\tCtrl+C", () => OnSelection(() => Copy(false))),
                Item_("Вставить\tCtrl+V", () => Paste(false)),
                Item_("Выделить всё\tCtrl+A", () => active?.SelectAll()),
                null,
                Item_("Найти\tCtrl+F", () => { Activate(); SearchBox.Focus(); SearchBox.SelectAll(); }));
            Menu("Вид",
                Item_("Значки\tCtrl+1", () => SetView(0), () => view == 0),
                Item_("Список\tCtrl+2", () => SetView(1), () => view == 1),
                Item_("Колонки\tCtrl+3", () => SetView(2), () => view == 2),
                Item_("Галерея\tCtrl+4", () => SetView(3), () => view == 3),
                null,
                Item_("Обновить\tF5", Reload),
                Item_("Показывать скрытые файлы\tCtrl+Shift+.", () => { hidden = !hidden; Reload(); }, () => hidden),
                Item_("Строка пути\tCtrl+Alt+P", TogglePathBar, () => settings.PathBar),
                null,
                Item_("Значки бокового меню: мелкие", () => SetSidebarSize(0), () => settings.SidebarSize == 0),
                Item_("Значки бокового меню: средние", () => SetSidebarSize(1), () => settings.SidebarSize == 1),
                Item_("Значки бокового меню: крупные", () => SetSidebarSize(2), () => settings.SidebarSize == 2),
                null,
                Item_("Сделать основным проводником", ToggleDefault, () => DefaultManager.Enabled),
                Item_("Заменить окна «Открыть» и «Сохранить»", ToggleDialogs, () => FileDialogs.Enabled),
                Item_("Углы окон как в Catalina", ToggleCorners, () => Corners.Enabled),
                Item_("Тени окон как в Catalina", ToggleShadows, () => WindowShadows.Enabled),
                Item_("Рабочий стол как в Finder", () => { if (DesktopAgent.Enabled) DesktopAgent.Disable(); else DesktopAgent.Enable(); }, () => DesktopAgent.Enabled));
            Menu("Сортировать",
                Item_("Имя", () => SortBy("Name"), () => sortKey == "Name"),
                Item_("Дата изменения", () => SortBy("Date"), () => sortKey == "Date"),
                Item_("Размер", () => SortBy("Size"), () => sortKey == "Size"),
                Item_("Тип", () => SortBy("Kind"), () => sortKey == "Kind"));
            Menu("Переход",
                Item_("Назад\tAlt+←", () => Go(-1)),
                Item_("Вперёд\tAlt+→", () => Go(1)),
                Item_("Вверх\tCtrl+↑", Up),
                null,
                Item_("Домой", () => GoTo(Environment.SpecialFolder.UserProfile)),
                Item_("Рабочий стол", () => GoTo(Environment.SpecialFolder.DesktopDirectory)),
                Item_("Документы", () => GoTo(Environment.SpecialFolder.MyDocuments)),
                Item_("Загрузки", () => Open(System.IO.Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile), "Downloads"))),
                null,
                Item_("Корзина", () => Open(Bin.Path)),
                Item_("Переход к папке…\tCtrl+Shift+G", () => Try(GoToFolder)));
            Menu("Окна",
                Item_("Свернуть", () => Frost.Minimize(this)),
                Item_("Развернуть", () => WindowState = WindowState == WindowState.Maximized ? WindowState.Normal : WindowState.Maximized),
                Item_("Во весь экран\tF11", ToggleFullScreen, () => IsFullScreen),
                Item_("Новое окно", () => new MainWindow(Folder).Show()));

            SetMenu(hwnd, menuBar);
            HwndSource.FromHwnd(hwnd).AddHook(MenuHook);
            RefreshMenu();
        }

        void RefreshMenu()
        {
            if (menuBar == IntPtr.Zero) return;
            for (int i = 0; i < commands.Count; i++)
                if (commands[i].Checked != null) CheckMenuItem(menuBar, FirstId + i, commands[i].Checked() ? 8 : 0);
        }

        IntPtr MenuHook(IntPtr hwnd, int msg, IntPtr wParam, IntPtr lParam, ref bool handled)
        {
            if (HideMenuPaint && (msg == 0x0091 || msg == 0x0092)) { handled = true; return (IntPtr)1; } // отрисовка строки меню и её пунктов

            // WM_NCPAINT не перехватывать: без него Windows отключает свою рамку и поверх окна рисуется старый заголовок
            if (msg == 0x0117) RefreshMenu();                                   // WM_INITMENUPOPUP
            else if (msg == 0x0112 && (wParam.ToInt64() & 0xFFF0) == 0xF100) handled = true; // Alt не уводит ввод в скрытое меню
            else if (msg == 0x0111 && lParam == IntPtr.Zero)                     // WM_COMMAND
            {
                int n = (int)(wParam.ToInt64() & 0xFFFF) - FirstId;
                if (n < 0 || n >= commands.Count) return IntPtr.Zero;
                handled = true;
                Dispatcher.BeginInvoke(DispatcherPriority.Normal, new Action(() => { Try(commands[n].Run); RefreshMenu(); }));
            }
            return IntPtr.Zero;
        }
    }
}
