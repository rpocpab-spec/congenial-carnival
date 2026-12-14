using System;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Interop;
using System.Windows.Shell;
using System.Windows.Threading;

namespace MacSafari
{
    /// <summary>
    /// Полный экран, как в macOS: видео (или F11) занимает весь монитор — без панели вкладок,
    /// строки меню и Dock.
    /// </summary>
    public partial class BrowserWindow
    {
        [StructLayout(LayoutKind.Sequential)] struct Bounds { public int Left, Top, Right, Bottom; }
        [StructLayout(LayoutKind.Sequential)] struct Display { public int Size; public Bounds Screen, Work; public int Flags; }
        [DllImport("user32.dll")] static extern IntPtr MonitorFromWindow(IntPtr h, int flags);
        [DllImport("user32.dll", EntryPoint = "GetMonitorInfoW")] static extern bool DisplayOf(IntPtr monitor, ref Display info);
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int height, uint flags);
        [DllImport("user32.dll", EntryPoint = "GetWindowRect")] static extern bool RectOf(IntPtr h, out Bounds r);

        bool keyFull, full;   // keyFull — включён клавишей F11 или из меню
        WindowState stateBefore;
        Bounds boundsBefore;
        ResizeMode resizeBefore;
        DispatcherTimer onTop;

        internal bool IsFullScreen => full;

        internal void ToggleFullScreen()
        {
            if (full)
            {
                keyFull = false;
                // видео тоже выходит из полного экрана
                if (current?.Core != null) { var _ = current.Core.ExecuteScriptAsync("document.fullscreenElement && document.exitFullscreen()"); }
                SetFull(false);
            }
            else { keyFull = true; SetFull(true); }
        }

        void UpdateFullScreen() => SetFull(keyFull || (current != null && !current.StartPage && current.Core != null && current.Core.ContainsFullScreenElement));

        void SetFull(bool on)
        {
            if (on == full) return;
            var h = new WindowInteropHelper(this).Handle;
            if (h == IntPtr.Zero) return;
            full = on;
            var chrome = WindowChrome.GetWindowChrome(this);
            // ограничение высоты, а не Visibility: вкладки и панели сами себя показывают при обновлениях
            foreach (var bar in new FrameworkElement[] { toolbarBorder, favBarBorder, tabBarBorder, findBar }) bar.MaxHeight = on ? 0 : double.PositiveInfinity;
            sidebar.MaxWidth = on ? 0 : double.PositiveInfinity;
            int corners = on ? 1 : 3, border = unchecked((int)(on ? 0xFFFFFFFE : 0xFFFFFFFF));
            DwmSetWindowAttribute(h, 33, ref corners, 4);
            DwmSetWindowAttribute(h, 34, ref border, 4);
            if (on)
            {
                stateBefore = WindowState;
                if (WindowState != WindowState.Normal) WindowState = WindowState.Normal;
                RectOf(h, out boundsBefore);
                resizeBefore = ResizeMode;
                ResizeMode = ResizeMode.NoResize;
                chrome.CaptionHeight = 0;
                chrome.ResizeBorderThickness = new Thickness(0);
                Shadow.Of(this)?.Hold(true);
                Cover(h);
                // Dock и строка меню тоже держатся поверх окон и могут вылезти обратно
                onTop = new DispatcherTimer { Interval = TimeSpan.FromMilliseconds(500) };
                onTop.Tick += (s, e) => { if (IsActive && WindowState == WindowState.Normal) Cover(h); };
                onTop.Start();
            }
            else
            {
                onTop?.Stop();
                Topmost = false;
                ResizeMode = resizeBefore;
                chrome.CaptionHeight = 38;
                chrome.ResizeBorderThickness = new Thickness(5);
                SetWindowPos(h, new IntPtr(-2), boundsBefore.Left, boundsBefore.Top, boundsBefore.Right - boundsBefore.Left, boundsBefore.Bottom - boundsBefore.Top, 0x0010);
                if (stateBefore == WindowState.Maximized) WindowState = WindowState.Maximized;
                Shadow.Of(this)?.Hold(false);
            }
        }

        void Cover(IntPtr h)
        {
            var info = new Display { Size = Marshal.SizeOf(typeof(Display)) };
            if (!DisplayOf(MonitorFromWindow(h, 2), ref info)) return;
            Topmost = true;
            var s = info.Screen;
            SetWindowPos(h, new IntPtr(-1), s.Left, s.Top, s.Right - s.Left, s.Bottom - s.Top, 0x0010);
        }

        /// <summary>Переключились на другую программу — не держимся поверх неё.</summary>
        void LeaveTop() { if (full) Topmost = false; }
    }
}
