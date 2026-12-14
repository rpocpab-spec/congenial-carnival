using System;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Interop;
using System.Windows.Shell;
using System.Windows.Threading;

namespace MacExplorer
{
    /// <summary>Полный экран по F11: весь монитор без строки меню и Dock; строка заголовка выезжает у верхнего края.</summary>
    public partial class MainWindow
    {
        [StructLayout(LayoutKind.Sequential)] struct Box { public int Left, Top, Right, Bottom; }
        [StructLayout(LayoutKind.Sequential)] struct Monitor { public int Size; public Box Screen, Work; public int Flags; }
        [DllImport("user32.dll")] static extern IntPtr MonitorFromWindow(IntPtr h, int flags);
        [DllImport("user32.dll", EntryPoint = "GetMonitorInfoW")] static extern bool GetMonitorInfo(IntPtr monitor, ref Monitor info);
        [DllImport("user32.dll")] static extern bool SetWindowPos(IntPtr h, IntPtr after, int x, int y, int w, int height, int flags);
        [DllImport("dwmapi.dll")] static extern int DwmSetWindowAttribute(IntPtr h, int attr, ref int value, int size);
        [DllImport("user32.dll", EntryPoint = "GetWindowRect")] static extern bool RectOf(IntPtr h, out Box r);

        bool full;
        WindowState stateBefore;
        Box boundsBefore;
        ResizeMode resizeBefore;
        DispatcherTimer onTop;

        internal bool IsFullScreen => full;

        internal void ToggleFullScreen() => SetFull(!full);

        void SetFull(bool on)
        {
            if (on == full) return;
            var h = new WindowInteropHelper(this).Handle;
            if (h == IntPtr.Zero) return;
            full = on;
            var chrome = WindowChrome.GetWindowChrome(this);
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
                if (chrome != null && !chrome.IsFrozen) chrome.ResizeBorderThickness = new Thickness(0);
                SetTitleRow(false);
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
                if (chrome != null && !chrome.IsFrozen) chrome.ResizeBorderThickness = new Thickness(5);
                SetWindowPos(h, new IntPtr(-2), boundsBefore.Left, boundsBefore.Top, boundsBefore.Right - boundsBefore.Left, boundsBefore.Bottom - boundsBefore.Top, 0x0010);
                if (stateBefore == WindowState.Maximized) WindowState = WindowState.Maximized;
                SetTitleRow(WindowState != WindowState.Maximized);
                Shadow.Of(this)?.Hold(false);
            }
        }

        void Cover(IntPtr h)
        {
            var info = new Monitor { Size = Marshal.SizeOf(typeof(Monitor)) };
            if (!GetMonitorInfo(MonitorFromWindow(h, 2), ref info)) return;
            Topmost = true;
            var s = info.Screen;
            SetWindowPos(h, new IntPtr(-1), s.Left, s.Top, s.Right - s.Left, s.Bottom - s.Top, 0x0010);
        }

        /// <summary>Переключились на другую программу — не держимся поверх неё.</summary>
        void LeaveTop() { if (full) Topmost = false; }
    }
}
