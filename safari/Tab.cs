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
        public bool StartPage = true;
        public bool Loading;
        public double Progress;
        public string Url = "";
        public string Title = "Начальная страница";
        public string Pending;
        public ImageSource Preview;
        public CoreWebView2 Core => View.CoreWebView2;
    }
}
