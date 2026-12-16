/* Python 教程页面脚本：语法高亮 / 复制代码 / 目录高亮 */
(function () {
  'use strict';

  const KEYWORDS = new Set((
    'False None True and as assert async await break class continue def del elif else ' +
    'except finally for from global if import in is lambda nonlocal not or pass raise ' +
    'return try while with yield match case'
  ).split(/\s+/));

  const TYPES = new Set((
    'print len range list dict set tuple str int float bool bytes bytearray type isinstance ' +
    'issubclass open enumerate zip map filter sum min max sorted reversed any all abs round ' +
    'input super property staticmethod classmethod object Exception ValueError TypeError ' +
    'KeyError IndexError RuntimeError StopIteration AttributeError ZeroDivisionError ' +
    'FileNotFoundError OSError NotImplementedError self cls FileNotFoundError ' +
    'NotImplemented Ellipsis iter next id hash repr format vars dir getattr setattr hasattr ' +
    'callable slice frozenset complex help input'
  ).split(/\s+/));

  // 顺序很重要：注释/字符串在前，标识符在后
  const TOKEN_RE = new RegExp([
    /#[^\n]*/.source,                                   // 行注释
    /"""(?:[^"\\]|\\.|"(?!""))*"""/.source,             // 三双引号字符串
    /'''[\s\S]*?'''/.source,                            // 三单引号字符串
    /(?:[rRbBfFuU]{1,2})?"(?:[^"\\\n]|\\.)*"/.source,   // 双引号（含前缀）
    /(?:[rRbBfFuU]{1,2})?'(?:[^'\\\n]|\\.)*'/.source,   // 单引号（含前缀）
    /^[ \t]*@[A-Za-z_][\w.]*/.source,                   // 装饰器
    /\b\d[\d_]*(?:\.[\d_]*)?(?:[eE][+-]?\d+)?[jJ]?\b/.source, // 数字
    /\b[A-Za-z_]\w*\b/.source                           // 标识符
  ].join('|'), 'gm');

  function esc(s) {
    return s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');
  }

  function highlight(code) {
    let html = '', last = 0, m;
    TOKEN_RE.lastIndex = 0;
    while ((m = TOKEN_RE.exec(code)) !== null) {
      const tok = m[0];
      html += esc(code.slice(last, m.index));
      let cls = '';
      const stripped = tok.replace(/^\s+/, '');
      if (stripped.startsWith('#')) cls = 'tok-com';
      else if (stripped.startsWith('@')) cls = 'tok-pre';
      else if (/["']/.test(tok)) cls = 'tok-str';
      else if (/^\d/.test(tok)) cls = 'tok-num';
      else if (KEYWORDS.has(tok)) cls = 'tok-key';
      else if (TYPES.has(tok)) cls = 'tok-type';
      else if (code[m.index + tok.length] === '(') cls = 'tok-fn';
      html += cls ? '<span class="' + cls + '">' + esc(tok) + '</span>' : esc(tok);
      last = m.index + tok.length;
    }
    html += esc(code.slice(last));
    return html;
  }

  // 1. 高亮所有代码块（支持 data-lang="text" 跳过）
  document.querySelectorAll('figure.code pre > code').forEach(function (el) {
    const fig = el.closest('figure.code');
    if (fig && fig.getAttribute('data-lang') === 'text') return;
    el.innerHTML = highlight(el.textContent);
  });

  // 2. 复制按钮
  document.querySelectorAll('figure.code .copy').forEach(function (btn) {
    btn.addEventListener('click', function () {
      const box = btn.closest('figure.code');
      const codeEl = box ? box.querySelector('pre > code') : null;
      if (!codeEl) return;
      const text = codeEl.textContent;
      const done = function () {
        const old = btn.textContent;
        btn.textContent = '已复制';
        setTimeout(function () { btn.textContent = old; }, 1200);
      };
      if (navigator.clipboard && navigator.clipboard.writeText) {
        navigator.clipboard.writeText(text).then(done, done);
      } else {
        const ta = document.createElement('textarea');
        ta.value = text;
        ta.style.position = 'fixed';
        ta.style.opacity = '0';
        document.body.appendChild(ta);
        ta.select();
        try { document.execCommand('copy'); done(); } catch (e) { /* 忽略 */ }
        document.body.removeChild(ta);
      }
    });
  });

  // 3. 目录高亮
  const links = Array.prototype.slice.call(document.querySelectorAll('.toc a[href^="#"]'));
  if (links.length) {
    const map = {};
    links.forEach(function (a) { map[a.getAttribute('href').slice(1)] = a; });
    const targets = Object.keys(map)
      .map(function (id) { return document.getElementById(id); })
      .filter(Boolean);

    let ticking = false;
    const onScroll = function () {
      if (ticking) return;
      ticking = true;
      requestAnimationFrame(function () {
        let current = null;
        for (const t of targets) {
          if (t.getBoundingClientRect().top <= 140) current = t.id;
        }
        links.forEach(function (a) { a.classList.remove('active'); });
        if (current && map[current]) map[current].classList.add('active');
        ticking = false;
      });
    };
    window.addEventListener('scroll', onScroll, { passive: true });
    onScroll();
  }
})();
