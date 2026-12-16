/* C++ 教程页面脚本：语法高亮 / 复制代码 / 目录高亮 */
(function () {
  'use strict';

  const KEYWORDS = new Set((
    'alignas alignof asm auto bool break case catch char class compl concept const consteval ' +
    'constexpr constinit const_cast continue decltype default delete do double dynamic_cast else enum ' +
    'explicit export extern false float for friend goto if inline int long mutable namespace new ' +
    'noexcept nullptr operator private protected public register reinterpret_cast requires return ' +
    'short signed sizeof static static_assert static_cast struct switch template this thread_local ' +
    'throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t while ' +
    'override final noexcept'
  ).split(/\s+/));

  const TYPES = new Set((
    'std string wstring u8string vector array deque list forward_list map multimap unordered_map set ' +
    'multiset unordered_set queue stack priority_queue pair tuple optional variant any unique_ptr ' +
    'shared_ptr weak_ptr make_unique make_shared size_t ptrdiff_t int8_t int16_t int32_t int64_t ' +
    'uint8_t uint16_t uint32_t uint64_t cout cin cerr clog endl printf ostream istream ifstream ' +
    'ofstream stringstream ostringstream istringstream function thread mutex lock_guard atomic ' +
    'bitset span string_view initializer_list iterator const_iterator numeric_limits allocator ' +
    'runtime_error logic_error invalid_argument out_of_range length_error bad_alloc exception ' +
    'nullptr_t FILE rand chrono duration'
  ).split(/\s+/));

  const TOKEN_RE = new RegExp([
    /\/\/[^\n]*/.source,                       // 行注释
    /\/\*[\s\S]*?\*\//.source,                 // 块注释
    /"(?:[^"\\\n]|\\.)*"/.source,              // 字符串
    /'(?:[^'\\\n]|\\.)*'/.source,              // 字符
    /^[ \t]*#[ \t]*[a-zA-Z]+/.source,          // 预处理指令
    /0[xX][0-9a-fA-F]+[uUlL]*/.source,         // 十六进制
    /\b\d[\d'.]*(?:[eE][+-]?\d+)?[uUlLfF]*\b/.source, // 数字
    /\b[A-Za-z_]\w*\b/.source                  // 标识符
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
      const head = tok.replace(/^\s+/, '');
      if (head.startsWith('//') || head.startsWith('/*')) cls = 'tok-com';
      else if (head[0] === '"' || head[0] === "'") cls = 'tok-str';
      else if (head[0] === '#') cls = 'tok-pre';
      else if (/^0[xX]/.test(head) || /^\d/.test(head)) cls = 'tok-num';
      else if (KEYWORDS.has(tok)) cls = 'tok-key';
      else if (TYPES.has(tok)) cls = 'tok-type';
      else if (code[m.index + tok.length] === '(') cls = 'tok-fn';
      html += cls ? '<span class="' + cls + '">' + esc(tok) + '</span>' : esc(tok);
      last = m.index + tok.length;
    }
    html += esc(code.slice(last));
    return html;
  }

  // 1. 高亮所有代码块
  document.querySelectorAll('figure.code pre > code').forEach(function (el) {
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
