/* 한라프로 3.0 DJGPP 판 설명서: 찾기
 *
 * search.js 가 모든 항목(제목, 문법에 나오는 이름, 기능, 본문)을 담고
 * 있다. 이름이 똑같은 것, 이름이 그 말로 시작하는 것, 제목이나 기능에
 * 들어 있는 것, 본문에 들어 있는 것 차례로 보여 준다. 고른 쪽에서는 찾은
 * 낱말을 칠해 둔다. 서버 없이 파일로 열어도 동작한다.
 */
(function () {
  var data = window.HLDOC || [];
  var q = document.getElementById("q");
  var box = document.getElementById("results");
  var sel = -1;

  function esc(s) {
    return s.replace(/[&<>"]/g, function (c) {
      return {"&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;"}[c];
    });
  }

  function snippet(text, word) {
    var i = text.toLowerCase().indexOf(word);
    if (i < 0) return esc(text.slice(0, 90));
    var a = Math.max(0, i - 40), b = Math.min(text.length, i + word.length + 60);
    return (a > 0 ? "…" : "") + esc(text.slice(a, i)) + "<mark>" +
      esc(text.slice(i, i + word.length)) + "</mark>" +
      esc(text.slice(i + word.length, b)) + (b < text.length ? "…" : "");
  }

  function search(text) {
    var w = text.trim().toLowerCase();
    if (!w) return [];
    var hits = [];
    data.forEach(function (d, k) {
      var score = 0, names = d.n.concat([d.t]);
      for (var i = 0; i < names.length; i++) {
        var n = names[i].toLowerCase();
        if (n === w || n.replace(/\.+$/, "") === w) { score = Math.max(score, 100); }
        else if (n.indexOf(w) === 0) { score = Math.max(score, 80 - n.length / 10); }
        else if (n.indexOf(w) > 0) { score = Math.max(score, 60 - n.length / 10); }
      }
      if (!score && d.s.toLowerCase().indexOf(w) >= 0) score = 40;
      if (!score && d.x.toLowerCase().indexOf(w) >= 0) score = 20;
      if (score) hits.push({d: d, score: score, k: k});
    });
    hits.sort(function (a, b) { return b.score - a.score || a.k - b.k; });
    return hits.slice(0, 80);
  }

  function show() {
    var w = q.value.trim().toLowerCase();
    var hits = search(q.value);
    sel = -1;
    if (!w) { box.className = ""; box.innerHTML = ""; return; }
    if (!hits.length) {
      box.innerHTML = '<div class="none">찾는 것이 없습니다.</div>';
    } else {
      box.innerHTML = hits.map(function (h) {
        var d = h.d;
        var s = h.score >= 40 ? (d.s ? esc(d.s.slice(0, 100)) : snippet(d.x, w))
                              : snippet(d.x, w);
        return '<a href="' + d.h.replace("#", "?q=" + encodeURIComponent(q.value.trim()) + "#") +
          '"><b>' + esc(d.t) + '</b><span class="p">' + esc(d.p) +
          '</span><span class="s">' + s + "</span></a>";
      }).join("");
    }
    box.className = "open";
  }

  function move(d) {
    var items = box.querySelectorAll("a");
    if (!items.length) return;
    if (sel >= 0) items[sel].className = "";
    sel = (sel + d + items.length) % items.length;
    items[sel].className = "sel";
    items[sel].scrollIntoView({block: "nearest"});
  }

  if (q) {
    q.addEventListener("input", show);
    q.addEventListener("focus", function () { if (q.value) show(); });
    q.addEventListener("keydown", function (e) {
      if (e.key === "ArrowDown") { move(1); e.preventDefault(); }
      else if (e.key === "ArrowUp") { move(-1); e.preventDefault(); }
      else if (e.key === "Enter") {
        var items = box.querySelectorAll("a");
        if (items.length) location.href = items[sel >= 0 ? sel : 0].href;
      } else if (e.key === "Escape") { box.className = ""; q.blur(); }
    });
    document.addEventListener("click", function (e) {
      if (!box.contains(e.target) && e.target !== q) box.className = "";
    });
    document.addEventListener("keydown", function (e) {
      if (e.key === "/" && document.activeElement !== q) {
        e.preventDefault(); q.focus(); q.select();
      }
    });
  }

  /* Paint the word searched for in the entry that was opened */
  function paint() {
    var m = /[?&]q=([^&#]*)/.exec(location.search);
    if (!m) return;
    var word = decodeURIComponent(m[1]);
    if (q) q.value = word;
    var root = location.hash ? document.getElementById(location.hash.slice(1)) : null;
    root = root || document.querySelector("main");
    if (!root || !word) return;
    var lw = word.toLowerCase();
    var walker = document.createTreeWalker(root, NodeFilter.SHOW_TEXT, null);
    var nodes = [], n;
    while ((n = walker.nextNode())) {
      if (n.nodeValue.toLowerCase().indexOf(lw) >= 0) nodes.push(n);
    }
    nodes.forEach(function (node) {
      var text = node.nodeValue, low = text.toLowerCase(), frag = document.createDocumentFragment();
      var pos = 0, i;
      while ((i = low.indexOf(lw, pos)) >= 0) {
        frag.appendChild(document.createTextNode(text.slice(pos, i)));
        var mk = document.createElement("mark");
        mk.textContent = text.slice(i, i + word.length);
        frag.appendChild(mk);
        pos = i + word.length;
      }
      frag.appendChild(document.createTextNode(text.slice(pos)));
      node.parentNode.replaceChild(frag, node);
    });
    var first = root.querySelector("mark");
    if (first && !location.hash) first.scrollIntoView({block: "center"});
  }
  paint();
})();
