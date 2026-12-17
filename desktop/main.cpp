#include "webview/webview.h"
#include "browser_core.hpp"
#include <string>

#ifdef _WIN32
#include <windows.h>
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
#else
int main() {
#endif
    webview::webview w(false, nullptr);
    w.set_title("CppBrowser");
    w.set_size(1280, 800, WEBVIEW_HINT_NONE);

    w.bind("cppNavigate", [&](const std::string& req) -> std::string {
        std::string raw = BrowserCore::extractFirstJsonString(req);
        std::string url = BrowserCore::normalizeUrl(raw);
        w.dispatch([&w, url]() { w.navigate(url); });
        return "{}";
    });

    w.bind("cppHome", [&](const std::string&) -> std::string {
        w.dispatch([&w]() { w.navigate(BrowserCore::getHomeUrl()); });
        return "{}";
    });

    // Изолированная панель навигации через Shadow DOM (не ломает стили сайтов)
    // Горячая клавиша Alt+L открывает и фокусирует адресную строку
    w.init(R"JS(
        (function() {
            if (window.top !== window.self) return;

            function mountBar() {
                if (document.getElementById('__cpp_browser_host')) return;

                const host = document.createElement('div');
                host.id = '__cpp_browser_host';
                host.style.cssText = 'position:fixed;top:8px;left:50%;transform:translateX(-50%);z-index:2147483647;font-family:system-ui,sans-serif;';
                const shadow = host.attachShadow({ mode: 'closed' });

                shadow.innerHTML = `
                    <style>
                        .bar {
                            display:flex;align-items:center;gap:6px;
                            background:rgba(24,24,27,0.94);color:#fff;
                            padding:6px 10px;border-radius:10px;
                            box-shadow:0 4px 16px rgba(0,0,0,0.35);
                            border:1px solid rgba(255,255,255,0.12);
                            width:min(760px, 92vw);box-sizing:border-box;
                        }
                        .bar.collapsed { width:auto;padding:4px 8px; }
                        .bar.collapsed .hideable { display:none; }
                        button {
                            background:#27272a;color:#f4f4f5;border:1px solid #3f3f46;
                            border-radius:6px;padding:4px 9px;cursor:pointer;font-size:13px;
                        }
                        button:hover { background:#3f3f46; }
                        input {
                            flex:1;min-width:120px;background:#09090b;color:#f4f4f5;
                            border:1px solid #3f3f46;border-radius:6px;padding:5px 10px;
                            font-size:13px;outline:none;
                        }
                        input:focus { border-color:#60a5fa; }
                    </style>
                    <div class="bar" id="bar">
                        <button class="hideable" id="back" title="Назад">&lt;</button>
                        <button class="hideable" id="fwd" title="Вперёд">&gt;</button>
                        <button class="hideable" id="rel" title="Обновить">R</button>
                        <button class="hideable" id="home" title="Домой">H</button>
                        <input class="hideable" id="url" type="text" placeholder="URL или поисковый запрос..." />
                        <button class="hideable" id="go">Go</button>
                        <button id="toggle" title="Свернуть/развернуть (Alt+L)">-</button>
                    </div>
                `;

                const bar = shadow.getElementById('bar');
                const input = shadow.getElementById('url');
                const toggleBtn = shadow.getElementById('toggle');
                input.value = window.location.href;

                const go = () => {
                    if (window.cppNavigate) window.cppNavigate(input.value);
                };

                shadow.getElementById('back').onclick = () => window.history.back();
                shadow.getElementById('fwd').onclick = () => window.history.forward();
                shadow.getElementById('rel').onclick = () => window.location.reload();
                shadow.getElementById('home').onclick = () => { if (window.cppHome) window.cppHome(); };
                shadow.getElementById('go').onclick = go;

                input.addEventListener('keydown', (e) => {
                    if (e.key === 'Enter') go();
                });
                input.addEventListener('focus', () => input.select());

                toggleBtn.onclick = () => {
                    const collapsed = bar.classList.toggle('collapsed');
                    toggleBtn.textContent = collapsed ? '+' : '-';
                };

                window.addEventListener('keydown', (e) => {
                    if (e.altKey && (e.key === 'l' || e.key === 'L')) {
                        e.preventDefault();
                        bar.classList.remove('collapsed');
                        toggleBtn.textContent = '-';
                        input.value = window.location.href;
                        input.focus();
                    }
                });

                document.documentElement.appendChild(host);
            }

            if (document.documentElement) {
                mountBar();
            } else {
                window.addEventListener('DOMContentLoaded', mountBar);
            }
        })();
    )JS");

    w.navigate(BrowserCore::getHomeUrl());
    w.run();
    return 0;
}
