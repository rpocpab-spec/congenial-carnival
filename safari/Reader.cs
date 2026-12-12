using System;
using System.Windows;

namespace MacSafari
{
    /// <summary>
    /// Режим Reader: находит статью и показывает только её. Размеры заголовка и цвет ссылок —
    /// из Reader.html прошивки; поиск статьи свой и попроще, чем у Safari.
    /// </summary>
    public partial class BrowserWindow
    {
        const string FindArticle =
            "function(){var best=null,score=0;document.querySelectorAll('article,main,section,div').forEach(function(e){var s=0;for(var c of e.children)if(c.tagName==='P')s+=c.textContent.trim().length;" +
            "if(s>score){score=s;best=e}});return score>1200?best:null}";

        static readonly string ReaderOnScript =
            "(function(){var art=(" + FindArticle + ")();if(!art)return false;" +
            "var o=document.createElement('div');o.id='__macreader';o.style.cssText='position:fixed;inset:0;z-index:2147483647;overflow:auto;background:#fff;color:#1b1b1b;font:20px/1.55 system-ui,-apple-system,\"Segoe UI\",sans-serif;opacity:0;transition:opacity .25s';" +
            "var p=document.createElement('div');p.style.cssText='max-width:700px;margin:0 auto;padding:48px 32px 80px;word-wrap:break-word';" +
            "var h=document.createElement('h1');h.textContent=(document.querySelector('h1')||{}).textContent||document.title;h.style.cssText='font:bold 1.95552em/1.2141em system-ui,sans-serif;margin:0 0 .5em;color:#1b1b1b';p.appendChild(h);" +
            "var c=art.cloneNode(true);c.querySelectorAll('script,style,iframe,nav,aside,form,button,input,select,footer,header,svg,noscript,h1').forEach(function(x){x.remove()});" +
            "c.querySelectorAll('*').forEach(function(x){for(var a of Array.from(x.attributes))if(!['href','src','alt','srcset','colspan','rowspan'].includes(a.name))x.removeAttribute(a.name);" +
            "if(x.tagName==='A')x.style.color='rgb(65,110,210)';if(x.tagName==='IMG'||x.tagName==='VIDEO')x.style.cssText='max-width:100%;height:auto;display:block;margin:.5em auto'});" +
            "p.appendChild(c);o.appendChild(p);document.documentElement.appendChild(o);o.tabIndex=0;o.focus();requestAnimationFrame(function(){o.style.opacity=1});return true})()";

        const string ReaderOffScript = "(function(){var o=document.getElementById('__macreader');if(o){o.style.opacity=0;setTimeout(function(){o.remove()},250)}})()";

        async void DetectReader(Tab t)
        {
            try
            {
                t.ReaderAvailable = await t.Core.ExecuteScriptAsync("!!(" + FindArticle + ")()") == "true";
                Refresh(t);
            }
            catch (Exception) { }
        }

        internal async void ToggleReader()
        {
            var t = current;
            if (t.StartPage || t.Core == null) return;
            if (t.ReaderOn) { t.ReaderOn = false; await t.Core.ExecuteScriptAsync(ReaderOffScript); }
            else t.ReaderOn = await t.Core.ExecuteScriptAsync(ReaderOnScript) == "true";
            Refresh(t);
        }
    }
}
