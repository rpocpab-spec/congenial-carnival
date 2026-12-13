using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Windows;
using System.Windows.Input;
using System.Windows.Interop;
using System.Windows.Media;

namespace MacExplorer
{
    /// <summary>
    /// Края для изменения размера, как на macOS: невидимые полоски чуть шире самого края — в основном снаружи окна.
    /// Это отдельные окна: внутри окна страница браузера закрывает его края и стрелки там не появляются.
    /// </summary>
    sealed partial class Shadow
    {
        const int Outside = 7, Inside = 3, CornerSize = 16;
        // HTLEFT, HTRIGHT, HTTOP, HTBOTTOM, затем углы: они должны лежать выше сторон
        static readonly int[] Sides = { 10, 11, 12, 15, 13, 14, 16, 17 };
        readonly List<(Window window, IntPtr handle, int hit)> grips = new List<(Window, IntPtr, int)>();
        bool gripsShown;

        [DllImport("user32.dll")] static extern bool ReleaseCapture();
        [DllImport("user32.dll")] static extern IntPtr SendMessage(IntPtr h, int msg, IntPtr w, IntPtr l);
        [DllImport("user32.dll")] static extern bool SetForegroundWindow(IntPtr h);
        [DllImport("user32.dll")] static extern bool GetCursorPos(out POINT p);
        [DllImport("user32.dll")] static extern bool IsWindowEnabled(IntPtr h);
        [StructLayout(LayoutKind.Sequential)] struct POINT { public int X, Y; }

        bool Resizable => (owner.ResizeMode == ResizeMode.CanResize || owner.ResizeMode == ResizeMode.CanResizeWithGrip) && owner.SizeToContent == SizeToContent.Manual;

        void CreateGrips()
        {
            foreach (var hit in Sides)
            {
                var grip = new Sheet
                {
                    WindowStyle = WindowStyle.None, AllowsTransparency = true, ResizeMode = ResizeMode.NoResize,
                    // почти прозрачный: совсем прозрачное окно мышь не замечает
                    Background = new SolidColorBrush(Color.FromArgb(1, 0, 0, 0)),
                    ShowInTaskbar = false, ShowActivated = false, Focusable = false, Width = 10, Height = 10, Left = -20000, Top = -20000, Title = "",
                    Cursor = hit == 10 || hit == 11 ? Cursors.SizeWE : hit == 12 || hit == 15 ? Cursors.SizeNS : hit == 13 || hit == 17 ? Cursors.SizeNWSE : Cursors.SizeNESW
                };
                var helper = new WindowInteropHelper(grip) { Owner = main };
                var h = helper.EnsureHandle();
                SetWindowLong(h, -20, GetWindowLong(h, -20) | 0x08000000 | 0x00000080);
                int square = 1, noBorder = unchecked((int)0xFFFFFFFE);
                DwmSetWindowAttribute(h, 33, ref square, 4);
                DwmSetWindowAttribute(h, 34, ref noBorder, 4);
                var code = hit;
                grip.MouseLeftButtonDown += (s, e) =>
                {
                    e.Handled = true;
                    ReleaseCapture();
                    SetForegroundWindow(main);
                    GetCursorPos(out var p);
                    SendMessage(main, 0x00A1, (IntPtr)code, (IntPtr)((p.Y << 16) | (p.X & 0xFFFF)));   // WM_NCLBUTTONDOWN
                };
                grips.Add((grip, h, hit));
            }
        }

        void PlaceGrips(bool shown, RECT r)
        {
            shown = shown && Resizable && IsWindowEnabled(main);
            if (shown && grips.Count == 0) CreateGrips();
            if (grips.Count == 0) return;
            if (!shown)
            {
                if (gripsShown) foreach (var g in grips) g.window.Hide();
                gripsShown = false;
                return;
            }
            var scale = GetDpiForWindow(main) / 96.0;
            int o = (int)Math.Round(Outside * scale), i = (int)Math.Round(Inside * scale), c = (int)Math.Round(CornerSize * scale);
            if (!gripsShown) foreach (var g in grips) g.window.Show();
            gripsShown = true;
            int left = r.Left - o, top = r.Top - o, right = r.Right + o, bottom = r.Bottom + o;
            foreach (var g in grips)
            {
                bool west = g.hit == 10 || g.hit == 13 || g.hit == 16, east = g.hit == 11 || g.hit == 14 || g.hit == 17;
                bool north = g.hit >= 12 && g.hit <= 14, south = g.hit >= 15;
                bool corner = (west || east) && (north || south);
                int x = west ? left : east ? r.Right - (corner ? c - o : i) : r.Left;
                int y = north ? top : south ? r.Bottom - (corner ? c - o : i) : r.Top;
                int w = corner ? c : west || east ? o + i : right - left - 2 * o;
                int h = corner ? c : north || south ? o + i : bottom - top - 2 * o;
                SetWindowPos(g.handle, IntPtr.Zero, x, y, w, h, 0x0010 | 0x0004);   // без активации и смены порядка
            }
        }

        void CloseGrips()
        {
            foreach (var g in grips) g.window.Close();
            grips.Clear();
            gripsShown = false;
        }
    }
}

