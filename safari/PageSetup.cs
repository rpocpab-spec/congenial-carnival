using System;
using System.Threading.Tasks;
using Microsoft.Web.WebView2.Core;

namespace MacSafari
{
    /// <summary>Что получает каждая новая вкладка: имя браузера (User-Agent) и полосы прокрутки, как в macOS.</summary>
    public partial class BrowserWindow
    {
        /// <summary>Safari 15.6.1 — последний для Catalina. Другой можно задать в настройках.</summary>
        internal const string SafariAgent = "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/15.6.1 Safari/605.1.15";

        // Стиль добавляется не тегом <style> (его запрещают некоторые сайты), а таблицей документа;
        // он в слое, поэтому собственные полосы прокрутки сайта остаются главнее — как в Safari.
        const string Scrollbars = @"(() => { try {
  const sheet = new CSSStyleSheet();
  sheet.replaceSync(`@layer mac-scrollbars {
    ::-webkit-scrollbar { width: 8px; height: 8px; background: transparent }
    ::-webkit-scrollbar-track, ::-webkit-scrollbar-corner { background: transparent }
    ::-webkit-scrollbar-thumb { background-color: rgba(0, 0, 0, 0.35); border-radius: 4px; border: 2px solid transparent; background-clip: content-box }
    ::-webkit-scrollbar-thumb:hover { background-color: rgba(0, 0, 0, 0.55) }
  }`);
  document.adoptedStyleSheets = [...document.adoptedStyleSheets, sheet];
} catch (e) { } })();";

        static async Task Prepare(CoreWebView2 c)
        {
            var agent = Store.Data.UserAgent?.Trim();
            try { c.Settings.UserAgent = string.IsNullOrEmpty(agent) ? SafariAgent : agent; } catch (Exception) { }
            try { await c.AddScriptToExecuteOnDocumentCreatedAsync(Scrollbars); } catch (Exception) { }
        }
    }
}
