using System;
using System.IO;
using System.Runtime.InteropServices;
using System.Text;
using System.Windows.Interop;

namespace MacSafari
{
    /// <summary>Thin wrapper over the WebKit C API of the Windows port (WebKit2.dll).</summary>
    static class WK
    {
        const string D = "WebKit2.dll";
        [StructLayout(LayoutKind.Sequential)] public struct RECT { public int L, T, R, B; }

        [DllImport("kernel32", CharSet = CharSet.Unicode, SetLastError = true)] static extern bool SetDllDirectory(string path);

        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKContextConfigurationCreate();
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKContextCreateWithConfiguration(IntPtr cfg);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKPageConfigurationCreate();
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern void WKPageConfigurationSetContext(IntPtr cfg, IntPtr context);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKViewCreate(RECT rect, IntPtr cfg, IntPtr parent);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKViewGetWindow(IntPtr view);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKViewGetPage(IntPtr view);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern void WKViewSetIsInWindow(IntPtr view, [MarshalAs(UnmanagedType.I1)] bool on);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKURLCreateWithUTF8CString(byte[] url);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKURLCopyString(IntPtr url);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern void WKPageLoadURL(IntPtr page, IntPtr url);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKPageCopyTitle(IntPtr page);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern IntPtr WKPageCopyActiveURL(IntPtr page);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern double WKPageGetEstimatedProgress(IntPtr page);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] static extern UIntPtr WKStringGetMaximumUTF8CStringSize(IntPtr s);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] static extern UIntPtr WKStringGetUTF8CString(IntPtr s, byte[] buffer, UIntPtr size);
        [DllImport(D, CallingConvention = CallingConvention.Cdecl)] public static extern void WKRelease(IntPtr obj);

        public static string EngineDir;
        static IntPtr context;

        public static void Init(string dir)
        {
            EngineDir = dir;
            if (!File.Exists(Path.Combine(dir, "WebKit2.dll"))) throw new FileNotFoundException("WebKit2.dll", dir);
            SetDllDirectory(dir);
            Environment.SetEnvironmentVariable("PATH", dir + ";" + Environment.GetEnvironmentVariable("PATH"));
            context = WKContextCreateWithConfiguration(WKContextConfigurationCreate());
        }

        public static IntPtr NewPageConfiguration()
        {
            var c = WKPageConfigurationCreate();
            WKPageConfigurationSetContext(c, context);
            return c;
        }

        public static IntPtr Url(string url)
        {
            return WKURLCreateWithUTF8CString(Encoding.UTF8.GetBytes(url + "\0"));
        }

        /// <summary>Converts a WKString that we own and releases it.</summary>
        public static string Take(IntPtr s)
        {
            if (s == IntPtr.Zero) return "";
            var size = (int)WKStringGetMaximumUTF8CStringSize(s);
            var buf = new byte[size + 1];
            var n = (int)WKStringGetUTF8CString(s, buf, (UIntPtr)size);
            WKRelease(s);
            return n > 0 ? Encoding.UTF8.GetString(buf, 0, n - 1) : "";
        }
    }

    /// <summary>One WebKit view hosted inside the WPF window.</summary>
    sealed class WebKitHost : HwndHost
    {
        IntPtr view;
        string pending;
        public IntPtr Page { get; private set; }

        [DllImport("user32")] static extern bool ShowWindow(IntPtr h, int cmd);
        [DllImport("user32")] static extern IntPtr SetParent(IntPtr child, IntPtr parent);

        protected override HandleRef BuildWindowCore(HandleRef parent)
        {
            view = WK.WKViewCreate(new WK.RECT { R = 800, B = 600 }, WK.NewPageConfiguration(), parent.Handle);
            Page = WK.WKViewGetPage(view);
            var hwnd = WK.WKViewGetWindow(view);
            SetParent(hwnd, parent.Handle);
            WK.WKViewSetIsInWindow(view, true);
            ShowWindow(hwnd, 5);
            if (pending != null) { Navigate(pending); pending = null; }
            return new HandleRef(this, hwnd);
        }

        protected override void DestroyWindowCore(HandleRef hwnd)
        {
            if (view != IntPtr.Zero) WK.WKRelease(view);
            view = IntPtr.Zero; Page = IntPtr.Zero;
        }

        public void Navigate(string url)
        {
            if (Page == IntPtr.Zero) { pending = url; return; }
            var u = WK.Url(url);
            WK.WKPageLoadURL(Page, u);
            WK.WKRelease(u);
        }

        public string Title => Page == IntPtr.Zero ? "" : WK.Take(WK.WKPageCopyTitle(Page));
        public double Progress => Page == IntPtr.Zero ? 0 : WK.WKPageGetEstimatedProgress(Page);
        public string Address
        {
            get
            {
                if (Page == IntPtr.Zero) return "";
                var u = WK.WKPageCopyActiveURL(Page);
                if (u == IntPtr.Zero) return "";
                var s = WK.Take(WK.WKURLCopyString(u));
                WK.WKRelease(u);
                return s;
            }
        }
    }
}
