using System;
using System.Threading.Tasks;
using Microsoft.Web.WebView2.Core;

namespace MacSafari
{
    /// <summary>Что получает каждая новая вкладка: имя браузера (User-Agent) и полосы прокрутки, как в macOS.</summary>
    public partial class BrowserWindow
    {
        /// <summary>Safari 15.6.1 — последний для Catalina. Google отдаёт ему прежнюю, старую главную. Другую строку можно задать в настройках.</summary>
        internal const string SafariAgent = "Mozilla/5.0 (Macintosh; Intel Mac OS X 10_15_7) AppleWebKit/605.1.15 (KHTML, like Gecko) Version/15.6.1 Safari/605.1.15";

        // Полоса прокрутки macOS лежит поверх страницы и видна только во время прокрутки. Стилями Chromium
        // такого не сделать, поэтому родная полоса убирается (в слое: свои полосы сайтов остаются главнее),
        // а поверх рисуется своя. CSSOM и таблицу документа не запрещает и строгий сайт.
        const string Scrollbars = @"(() => { try {
  const sheet = new CSSStyleSheet();
  sheet.replaceSync('@layer mac-scrollbars { ::-webkit-scrollbar { width: 0; height: 0 } }');
  document.adoptedStyleSheets = [...document.adoptedStyleSheets, sheet];

  // старому Safari Google отдаёт страницу, где строка поиска обводится чёрной рамкой фокуса Chromium
  if (/(^|\.)google\.[a-z.]+$/.test(location.hostname)) {
    const ring = new CSSStyleSheet();
    ring.replaceSync('input[name=q]:focus, input[name=q]:focus-visible, textarea[name=q]:focus, textarea[name=q]:focus-visible { outline: none !important }');
    document.adoptedStyleSheets = [...document.adoptedStyleSheets, ring];
  }

  const bars = {}, last = new WeakMap();
  const put = (e, list) => { for (const k in list) e.style.setProperty(k, list[k], 'important'); };
  const page = () => document.scrollingElement || document.documentElement;

  // размеры прокручиваемой области по одной оси; null, если полоса там не положена
  const measure = (el, v) => {
    const root = el === page();
    const cs = getComputedStyle(el);
    const flow = v ? cs.overflowY : cs.overflowX;
    if (root) {
      if (flow === 'hidden' || (document.body && (v ? getComputedStyle(document.body).overflowY : getComputedStyle(document.body).overflowX) === 'hidden')) return null;
      if ((v ? innerWidth - el.clientWidth : innerHeight - el.clientHeight) > 0) return null;   // у сайта своя
    } else {
      if (flow !== 'auto' && flow !== 'scroll' && flow !== 'overlay') return null;
      const taken = v ? el.offsetWidth - el.clientWidth - parseFloat(cs.borderLeftWidth) - parseFloat(cs.borderRightWidth)
                      : el.offsetHeight - el.clientHeight - parseFloat(cs.borderTopWidth) - parseFloat(cs.borderBottomWidth);
      if (taken >= 1) return null;
    }
    if (cs.scrollbarWidth === 'none' || getComputedStyle(el, '::-webkit-scrollbar').display === 'none') return null;   // сайт спрятал полосу
    const size = v ? el.scrollHeight : el.scrollWidth, client = v ? el.clientHeight : el.clientWidth;
    if (size <= client + 1) return null;
    const r = el.getBoundingClientRect();
    const view = root ? { left: 0, top: 0, width: el.clientWidth, height: el.clientHeight }
                      : { left: r.left + el.clientLeft, top: r.top + el.clientTop, width: el.clientWidth, height: el.clientHeight };
    const track = client - 4, len = Math.min(track, Math.max(24, track * client / size));
    let at = (v ? el.scrollTop : el.scrollLeft) / (size - client);
    if (at < 0) at += 1;
    return { view, size, client, track, len, start: 2 + (track - len) * Math.min(1, Math.max(0, at)) };
  };

  const make = v => {
    const bar = document.createElement('mac-scrollbar'), thumb = document.createElement('mac-thumb');
    bar.setAttribute('data-axis', v ? 'y' : 'x');
    bar.style.cssText = 'all: initial !important';
    thumb.style.cssText = 'all: initial !important';
    put(bar, { position: 'fixed', 'z-index': '2147483647', display: 'none', 'box-sizing': 'border-box' });
    put(thumb, { position: 'absolute', display: 'block', 'border-radius': '6px' });
    bar.appendChild(thumb);
    const state = { bar, thumb, el: null, hot: false, drag: null, timer: 0, gone: 0 };

    state.draw = () => {
      const m = state.el && state.el.isConnected ? measure(state.el, v) : null;
      if (!m) { put(bar, { display: 'none' }); return; }
      const wide = state.hot || state.drag, t = wide ? 11 : 7;
      put(bar, v ? { left: (m.view.left + m.view.width - 15) + 'px', top: m.view.top + 'px', width: '15px', height: m.view.height + 'px' }
                 : { left: m.view.left + 'px', top: (m.view.top + m.view.height - 15) + 'px', height: '15px', width: m.view.width + 'px' });
      put(bar, { background: wide ? 'rgba(250, 250, 250, 0.85)' : 'transparent' });
      put(thumb, v ? { top: m.start + 'px', height: m.len + 'px', right: '2px', width: t + 'px', left: 'auto', bottom: 'auto' }
                   : { left: m.start + 'px', width: m.len + 'px', bottom: '2px', height: t + 'px', top: 'auto', right: 'auto' });
      put(thumb, { background: 'rgba(0, 0, 0, ' + (wide ? 0.55 : 0.35) + ')' });
    };
    state.show = el => {
      state.el = el;
      if (bar.parentNode !== document.documentElement) document.documentElement.appendChild(bar);
      clearTimeout(state.timer); clearTimeout(state.gone);
      put(bar, { display: 'block', transition: 'none', opacity: '1' });
      state.draw();
      state.later();
    };
    state.later = () => {
      clearTimeout(state.timer);
      state.timer = setTimeout(() => {
        if (state.hot || state.drag) return;
        put(bar, { transition: 'opacity 0.3s', opacity: '0' });
        state.gone = setTimeout(() => put(bar, { display: 'none' }), 320);
      }, 900);
    };

    const along = e => v ? e.clientY : e.clientX;
    const move = to => { if (v) state.el.scrollTop = to; else state.el.scrollLeft = to; };
    bar.addEventListener('pointerenter', () => { state.hot = true; clearTimeout(state.timer); clearTimeout(state.gone); put(bar, { opacity: '1' }); state.draw(); });
    bar.addEventListener('pointerleave', () => { state.hot = false; state.draw(); state.later(); });
    bar.addEventListener('pointerdown', e => {
      e.preventDefault(); e.stopPropagation();
      const m = state.el && measure(state.el, v);
      if (!m || e.button !== 0) return;
      const inBar = along(e) - (v ? m.view.top : m.view.left);
      if (inBar < m.start || inBar > m.start + m.len)     // щелчок по дорожке: ползунок прыгает туда
        move((inBar - 2 - m.len / 2) / Math.max(1, m.track - m.len) * (m.size - m.client));
      state.drag = { from: along(e), pos: v ? state.el.scrollTop : state.el.scrollLeft, k: (m.size - m.client) / Math.max(1, m.track - m.len) };
      bar.setPointerCapture(e.pointerId);
    });
    bar.addEventListener('pointermove', e => { if (state.drag) move(state.drag.pos + (along(e) - state.drag.from) * state.drag.k); });
    bar.addEventListener('lostpointercapture', () => { state.drag = null; state.draw(); state.later(); });
    bar.addEventListener('click', e => { e.preventDefault(); e.stopPropagation(); });
    return state;
  };

  document.addEventListener('scroll', e => {
    const el = e.target === document ? page() : e.target;
    if (!el || el.nodeType !== 1) return;
    const was = last.get(el) || { x: 0, y: 0 }, now = { x: el.scrollLeft, y: el.scrollTop };
    last.set(el, now);
    for (const v of [true, false]) {
      if ((v ? now.y === was.y : now.x === was.x) || !measure(el, v)) continue;
      const key = v ? 'y' : 'x';
      (bars[key] || (bars[key] = make(v))).show(el);
    }
  }, { capture: true, passive: true });
} catch (e) { } })();";

        static async Task Prepare(CoreWebView2 c)
        {
            var agent = Store.Data.UserAgent?.Trim();
            try { c.Settings.UserAgent = string.IsNullOrEmpty(agent) ? SafariAgent : agent; } catch (Exception) { }
            try { await c.AddScriptToExecuteOnDocumentCreatedAsync(Scrollbars); } catch (Exception) { }
        }
    }
}
