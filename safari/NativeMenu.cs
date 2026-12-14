using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Interop;
using System.Windows.Threading;

namespace MacSafari
{
    /// <summary>
    /// Обычное меню Windows. В самом окне его не видно (рамку рисуем сами), но программы с общей
    /// верхней строкой меню (MyDockFinder) читают именно его и присылают назад WM_COMMAND.
    /// </summary>
    public partial class BrowserWindow
    {
        [DllImport("user32.dll")] static extern IntPtr CreateMenu();
        [DllImport("user32.dll")] static extern IntPtr CreatePopupMenu();
        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern bool AppendMenu(IntPtr menu, int flags, IntPtr id, string text);
        [DllImport("user32.dll")] static extern bool SetMenu(IntPtr hwnd, IntPtr menu);
        [DllImport("user32.dll")] static extern int CheckMenuItem(IntPtr menu, int id, int flags);

        [DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern IntPtr DefWindowProc(IntPtr hwnd, int msg, IntPtr wParam, IntPtr lParam);
        [DllImport("gdi32.dll")] static extern IntPtr CreateRectRgn(int left, int top, int right, int bottom);
        [DllImport("gdi32.dll")] static extern bool DeleteObject(IntPtr handle);

        const int Caption = 0x00C00000; // WS_CAPTION
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr hwnd, int index);
        [DllImport("user32.dll")] static extern int SetWindowLong(IntPtr hwnd, int index, int value);
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr hwnd, IntPtr after, int x, int y, int cx, int cy, int flags);
        [DllImport("user32.dll")] static extern IntPtr MonitorFromWindow(IntPtr hwnd, int flags);
        [DllImport("user32.dll")] static extern bool GetMonitorInfo(IntPtr monitor, ref Monitor info);
        internal struct Box { public int Left, Top, Right, Bottom; }
        internal struct Monitor { public int Size; public Box Screen, Work; public int Flags; }

        void RemoveCaption(IntPtr hwnd)
        {
            SetWindowLong(hwnd, -16, GetWindowLong(hwnd, -16) & ~Caption);
            SetWindowPos(hwnd, IntPtr.Zero, 0, 0, 0, 0, 0x37); // пересчитать рамку, не двигая окно
        }

        /// <summary>Без заголовка Windows разворачивает окно на весь монитор; ограничиваем рабочей областью (панель и док видны).</summary>
        static void FitWorkArea(IntPtr hwnd, IntPtr minMax)
        {
            var info = new Monitor { Size = Marshal.SizeOf(typeof(Monitor)) };
            if (!GetMonitorInfo(MonitorFromWindow(hwnd, 2), ref info)) return;
            Marshal.WriteInt32(minMax, 8, info.Work.Right - info.Work.Left);
            Marshal.WriteInt32(minMax, 12, info.Work.Bottom - info.Work.Top);
            Marshal.WriteInt32(minMax, 16, info.Work.Left - info.Screen.Left);
            Marshal.WriteInt32(minMax, 20, info.Work.Top - info.Screen.Top);
        }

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

            // меню с названием программы MyDockFinder добавляет сам: своё дало бы второе «Safari»
            Menu("Файл",
                Item_("Новое окно\tCtrl+N", () => new BrowserWindow().Show()),
                Item_("Новое частное окно\tCtrl+Shift+N", () => new BrowserWindow(true).Show()),
                Item_("Новая вкладка\tCtrl+T", () => NewTab(null, true)),
                Item_("Открыть адрес…\tCtrl+L", FocusAddress),
                null,
                Item_("Закрыть окно\tCtrl+Shift+W", Close),
                Item_("Закрыть вкладку\tCtrl+W", CloseKey),
                null,
                Item_("Напечатать…\tCtrl+P", () => current.Core?.ShowPrintUI()),
                null,
                Item_("Настройки…\tCtrl+,", () => Prefs.Show(this)),
                Item_("Завершить Safari", () => Application.Current.Shutdown()));
            Menu("Правка",
                Item_("Скопировать ссылку", () => { if (!current.StartPage) Clipboard.SetText(current.Url); }),
                Item_("Найти…\tCtrl+F", ShowFind));
            Menu("Вид",
                Item_("Строка избранного\tCtrl+Shift+B", ToggleFavoritesBar, () => Store.Data.FavoritesBar),
                Item_("Всегда показывать строку вкладок", () => { Store.Data.AlwaysTabBar = !Store.Data.AlwaysTabBar; Store.Save(); UpdateTabs(); }, () => Store.Data.AlwaysTabBar),
                Item_("Боковое меню\tCtrl+Shift+L", ToggleSidebar),
                Item_("Показать режим Reader\tCtrl+Shift+R", ToggleReader, () => current.ReaderOn),
                Item_("Обзор вкладок\tCtrl+Shift+\\", ToggleOverview),
                Item_("Загрузки\tCtrl+J", ShowDownloads),
                null,
                Item_("Обновить страницу\tCtrl+R", Reload),
                Item_("Фактический размер\tCtrl+0", () => Zoom(0)),
                Item_("Увеличить\tCtrl++", () => Zoom(1.1)),
                Item_("Уменьшить\tCtrl+-", () => Zoom(1 / 1.1)),
                null,
                Item_("Во весь экран\tF11", ToggleFullScreen, () => IsFullScreen));
            Menu("История",
                Item_("Показать всю историю\tCtrl+Y", () => ShowSidebar(true)),
                null,
                Item_("Назад\tCtrl+[", () => current.Core?.GoBack()),
                Item_("Вперёд\tCtrl+]", () => current.Core?.GoForward()),
                Item_("Начальная страница", Home),
                null,
                Item_("Открыть закрытую вкладку\tCtrl+Shift+T", Reopen),
                null,
                Item_("Очистить историю…", () => ClearHistory()));
            Menu("Закладки",
                Item_("Показать закладки", () => ShowSidebar(false)),
                Item_("Добавить закладку…\tCtrl+D", AddFavorite));
            Menu("Окно",
                Item_("Свернуть", () => Frost.Minimize(this)),
                Item_("Развернуть", () => WindowState = WindowState == WindowState.Maximized ? WindowState.Normal : WindowState.Maximized),
                null,
                Item_("Предыдущая вкладка\tCtrl+Shift+Tab", () => Step(-1)),
                Item_("Следующая вкладка\tCtrl+Tab", () => Step(1)),
                Item_("Закрепить вкладку", () => TogglePin(current), () => current.Pinned));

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

            // У окна без WS_CAPTION Windows никогда не рисует поверх него свою рамку и белую линию под меню
            // (а меню для верхней панели остаётся). WPF может вернуть этот стиль, поэтому вырезаем и здесь.
            if (msg == 0x007C && wParam.ToInt64() == -16)
                Marshal.WriteInt32(lParam, 4, Marshal.ReadInt32(lParam, 4) & ~Caption);
            if (msg == 0x0024) FitWorkArea(hwnd, lParam);                       // WM_GETMINMAXINFO
            if (msg == 0x0117) RefreshMenu();                                   // WM_INITMENUPOPUP
            else if (msg == 0x00A5 && wParam.ToInt64() == 2) { handled = true; Dispatcher.BeginInvoke(DispatcherPriority.Normal, new Action(ShowToolbarMenu)); }
            else if (msg == 0x0112 && (wParam.ToInt64() & 0xFFF0) == 0xF100) handled = true; // Alt не уводит ввод в скрытое меню
            else if (msg == 0x0111 && lParam == IntPtr.Zero)                     // WM_COMMAND
            {
                int n = (int)(wParam.ToInt64() & 0xFFFF) - FirstId;
                if (n < 0 || n >= commands.Count) return IntPtr.Zero;
                handled = true;
                Dispatcher.BeginInvoke(DispatcherPriority.Normal, new Action(() => { commands[n].Run(); RefreshMenu(); }));
            }
            return IntPtr.Zero;
        }
    }
}
