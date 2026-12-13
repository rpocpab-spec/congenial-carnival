using System;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Interop;
using System.Windows.Media;
using System.Windows.Shell;

namespace MacSafari
{
    /// <summary>Размытие того, что за окном (акрил Windows 11 22H2+), вместо «вибрации» macOS.</summary>
    static class Backdrop
    {
        [DllImport("dwmapi.dll")] static extern int DwmSetWindowAttribute(IntPtr hwnd, int attr, ref int value, int size);
        [DllImport("user32.dll")] static extern int GetWindowLong(IntPtr hwnd, int index);
        [DllImport("user32.dll")] static extern int SetWindowLong(IntPtr hwnd, int index, int value);

        [DllImport("user32.dll")] static extern IntPtr SendMessage(IntPtr hwnd, int msg, IntPtr wParam, IntPtr lParam);

        /// <summary>
        /// Windows гасит размытие у неактивного окна. Сообщаем системной рамке, что окно активно (WM_NCACTIVATE),
        /// сама программа при этом остаётся неактивной и ввод не перехватывает.
        /// </summary>
        public static void KeepBackdrop(Window w)
        {
            var h = new WindowInteropHelper(w).Handle;
            // lParam = -1: только сменить состояние, ничего не перерисовывать. С нулём Windows рисует поверх окна
            // свою синюю «классическую» рамку и белую линию под скрытым меню.
            if (h != IntPtr.Zero) SendMessage(h, 0x0086, (IntPtr)1, (IntPtr)(-1));
        }

        [DllImport("user32.dll")] static extern bool ShowWindow(IntPtr hwnd, int command);

        /// <summary>Спрятать окно сразу, без системной анимации закрытия.</summary>
        public static void VanishNow(Window w)
        {
            var h = new WindowInteropHelper(w).Handle;
            if (h == IntPtr.Zero) return;
            int off = 1; // DWMWA_TRANSITIONS_FORCEDISABLED
            DwmSetWindowAttribute(h, 3, ref off, 4);
            ShowWindow(h, 0);
        }

        public static bool Supported => Environment.OSVersion.Version.Build >= 22621;

        /// <summary>Убирает системные кнопки окна: вместо них свои три кружка.</summary>
        public static void HideSystemButtons(Window w)
        {
            var h = new WindowInteropHelper(w).Handle;
            SetWindowLong(h, -16, GetWindowLong(h, -16) & ~0x00080000);
        }

        /// <summary>Рамку окна всегда рисует DWM: иначе поверх окна может появиться классический заголовок.</summary>
        public static void ComposedFrame(Window w)
        {
            int enabled = 2; // DWMNCRP_ENABLED
            DwmSetWindowAttribute(new WindowInteropHelper(w).Handle, 2, ref enabled, 4);
        }

        public static bool Apply(Window w)
        {
            if (!Supported) return false;
            var h = new WindowInteropHelper(w).Handle;
            int acrylic = 3, light = 0;
            DwmSetWindowAttribute(h, 20, ref light, 4);
            if (DwmSetWindowAttribute(h, 38, ref acrylic, 4) != 0) return false;
            WindowChrome.SetWindowChrome(w, new WindowChrome
            {
                CaptionHeight = 38, ResizeBorderThickness = new Thickness(5), GlassFrameThickness = new Thickness(-1),
                CornerRadius = new CornerRadius(0), UseAeroCaptionButtons = false
            });
            HwndSource.FromHwnd(h).CompositionTarget.BackgroundColor = Colors.Transparent;
            w.Background = Brushes.Transparent;
            return true;
        }
    }
}
