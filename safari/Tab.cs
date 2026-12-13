using System;
using System.Windows;
using System.Windows.Media;
using Microsoft.Web.WebView2.Core;
using Microsoft.Web.WebView2.Wpf;

namespace MacSafari
{
    sealed class Tab
    {
        public WebView2 View;
        public Tab Parent;
        public bool Pinned;
        /// <summary>«Избранное», открытое вместе с окном: остаётся на месте, сайты из него открываются рядом.</summary>
        public bool Home;
        public bool Veiled;
        public Action<bool> Ready;
        /// <summary>Идущий сейчас снимок страницы для обзора вкладок.</summary>
        public System.Threading.Tasks.Task Capturing;
        public DateTime CaptureStarted;
        public bool StartPage = true;
        public bool Loading;
        public double Progress;
        public string Url = "";
        public string Title = "Избранное";
        public string Pending;
        public ImageSource Preview;
        public ImageSource Favicon;
        public bool ReaderAvailable;
        public bool ReaderOn;
        public CoreWebView2 Core => View.CoreWebView2;
    }
}
