#!/usr/bin/env python3
"""
Build the HTML manual of the DJGPP port of Hanla Pro 3.0 (doc/*.html).

The text of the reference manual comes from the original HWP 3.0 files
(HLPRO30/HLIB/MANUAL/MANUAL??.HWP), turned into UTF-8 text once and kept in
tools/orig/.  tools/portedit.py changes that text for the DJGPP port (what
is left out, what works differently), and tools/pages/*.html are the guide
pages written for the port.  This script puts it all together:

    python tools/mkdoc.py          (run in the doc directory)

The result needs no server: open doc/index.html in a browser.  Searching
uses search.js, an index of every entry built here.
"""
import html
import json
import os
import re
import sys
import unicodedata

HERE = os.path.dirname(os.path.abspath(__file__))
DOC = os.path.dirname(HERE)
ORIG = os.path.join(HERE, "orig")
PAGES = os.path.join(HERE, "pages")

sys.path.insert(0, HERE)
import portedit                                     # noqa: E402

# The parts of the reference manual: page, title, English title, files.
# The BGI interface library (MANUAL41) is not part of the port.
PARTS = [
    ("out",   "출력 라이브러리", "Output Library",
     [11, 12, 13, 14, 15, 16, 17, 18]),
    ("in",    "입력 라이브러리", "Input Library",
     [21, 22, 23, 24, 25, 26, 27, 28]),
    ("font",  "글꼴 라이브러리", "Font Library", [31, 32]),
    ("mouse", "마우스 라이브러리", "Mouse Library",
     [51, 52, 53, 54, 55, 56]),
    ("win",   "창출력 라이브러리", "Windowed Output Library", [61, 62]),
    ("dev",   "초기화·링크 라이브러리", "Initialization·Link Library", [71]),
]

# Guide pages written for the port: page, title (the file is pages/page.html)
GUIDES = [
    ("readme",   "먼저 읽어 보기"),
    ("install",  "설치와 컴파일"),
    ("examples", "예제 컴파일 방법"),
    ("source",   "소스 컴파일과 라이브러리화"),
    ("port",     "DJGPP 판에서 달라진 점"),
]

SECTIONS = ["기능", "문법", "헤더", "해설", "반환", "관련 함수", "관련 변수",
            "관련 자료형", "관련 상수", "사용 예", "주의", "호환성", "참고",
            "DJGPP 판"]
SECTION_RE = re.compile(r"^ +(%s)$" % "|".join(SECTIONS))
CHAPTER_RE = re.compile(r"^제(\d+)장 (.+)$")
BOX = set("┌┐└┘├┤┬┴┼─│╔╗╚╝╠╣╦╩╬═║┏┓┗┛┃━┠┨┯┷┿╂╞╡╪╟╢╤╧╫┎┒┖┚┍┑┕┙")
VBAR = set("│║┃")
BULLET = set("①②③④⑤⑥⑦⑧⑨⑩⑪⑫⑬⑭⑮∘◇※*·•○●□■◆▶☞")
WRAPWIDTH = 58          # A prose line this wide or wider was wrapped
PARAWIDTH = 80          # No line of the original is wider


def width(s):
    return sum(2 if unicodedata.east_asian_width(c) in "WF" else 1 for c in s)


def esc(s):
    return html.escape(s, quote=False)


def anchor_of(title, used):
    a = re.sub(r"[^0-9A-Za-z_가-힣]+", "", title.replace("...", "_"))
    a = a.strip("_") or "x"
    base, n = a, 2
    while a in used:
        a = "%s-%d" % (base, n)
        n += 1
    used.add(a)
    return a


# --- reading the text --------------------------------------------------

def read_part_lines(numbers):
    lines = []
    for n in numbers:
        text = open(os.path.join(ORIG, "MANUAL%d.txt" % n),
                    encoding="utf-8-sig").read()
        ls = [l.rstrip("\r") for l in text.split("\n")]
        if len(ls) > 3 and ls[1].startswith("━"):     # Running head
            ls = ls[4:]
        lines += ls
    # Pages left blank on purpose and the part's own title page
    out, i = [], 0
    while i < len(lines):
        if (i + 2 < len(lines) and lines[i].startswith("┌")
                and "원래 빈 쪽입니다" in lines[i + 1]):
            i += 3
            continue
        out.append(lines[i])
        i += 1
    return out


def parse_part(lines, title, entitle):
    """[(chapter title, [entry])], entry = dict(title, sections)"""
    # Skip the title page: everything before the first chapter
    i = 0
    while i < len(lines) and not CHAPTER_RE.match(lines[i].strip()):
        i += 1
    chapters = []
    entry = None
    section = None
    while i < len(lines):
        line = lines[i]
        m = CHAPTER_RE.match(line.strip())
        if m and not line.startswith(" "):
            chapters.append({"title": "제%s장 %s" % (m.group(1),
                                                   m.group(2).strip()),
                             "intro": [], "entries": []})
            entry = None
            i += 1
            continue
        if i + 1 < len(lines) and lines[i + 1].startswith("═══") \
                and line.strip() and not line.startswith(" "):
            entry = {"title": line.strip(), "sections": []}
            chapters[-1]["entries"].append(entry)
            section = None
            i += 2
            continue
        m = SECTION_RE.match(line)
        if m and entry is not None:
            section = [m.group(1), []]
            entry["sections"].append(section)
            i += 1
            continue
        if entry is None:
            chapters[-1]["intro"].append(line)
        elif section is None:
            entry["sections"].append(["", [line]])
            section = entry["sections"][-1]
        else:
            section[1].append(line)
        i += 1
    for ch in chapters:
        for e in ch["entries"]:
            for s in e["sections"]:
                while s[1] and not s[1][-1].strip():
                    s[1].pop()
                while s[1] and not s[1][0].strip():
                    s[1].pop(0)
    return chapters


# --- names and links ---------------------------------------------------

IDENT = re.compile(r"\b_?_?[A-Za-z][A-Za-z0-9_]*\b")


def syntax_names(lines):
    names = set()
    text = " ".join(lines)
    for m in re.finditer(r"([A-Za-z_][A-Za-z0-9_]*)\s*\(", text):
        names.add(m.group(1))
    for m in re.finditer(r"#define\s+([A-Za-z_][A-Za-z0-9_]*)", text):
        names.add(m.group(1))
    for m in re.finditer(r"\b(?:extern|typedef)\b[^;]*?([A-Za-z_][A-Za-z0-9_]*)"
                         r"\s*(?:\[[^\]]*\])?\s*;", text):
        names.add(m.group(1))
    return names - {"if", "while", "for", "switch", "return", "sizeof",
                    "void", "int", "char", "far", "near", "struct",
                    "unsigned", "long", "word", "byte", "bool"}


class Linker:
    def __init__(self):
        self.targets = {}       # name -> href

    def add(self, name, href, strong=False):
        if strong or name not in self.targets:
            self.targets[name] = href

    def link_text(self, text, here=None):
        """Escape text and link known identifiers"""
        out, pos = [], 0
        for m in IDENT.finditer(text):
            name = m.group(0)
            href = self.targets.get(name)
            if href is None and name.endswith("..."):
                href = self.targets.get(name)
            out.append(esc(text[pos:m.start()]))
            if href and href != here:
                out.append('<a href="%s">%s</a>' % (href, esc(name)))
            else:
                out.append(esc(name))
            pos = m.end()
        out.append(esc(text[pos:]))
        return "".join(out)


# --- rendering blocks ----------------------------------------------------

def is_box(line):
    s = line.lstrip()
    return bool(s) and s[0] in BOX


def cells_of(line, cuts):
    """Split a box line at the display columns in cuts"""
    out, col, cur = [], 0, []
    bounds = list(cuts)
    for ch in line:
        if bounds and col == bounds[0]:
            out.append("".join(cur))
            cur = []
            bounds.pop(0)
        else:
            cur.append(ch)
        col += width(ch)
    out.append("".join(cur))
    return out


def box_table(lines, linker):
    """A box drawn with line characters as an HTML table, or None"""
    lines = [l.rstrip() for l in lines]
    top, bottom = lines[0], lines[-1]
    if not (top.lstrip().startswith(("┌", "╔", "┏"))
            and bottom.lstrip().startswith(("└", "╚", "┗"))):
        return None
    indent = len(top) - len(top.lstrip())
    lines = [l[indent:] if l[:indent].strip() == "" else None for l in lines]
    if None in lines:
        return None
    total = width(lines[0])
    # Column boundaries: every display column where some content line has
    # a vertical bar, the outer two included
    def bars(l):
        cols, col = [], 0
        for ch in l:
            if ch in VBAR:
                cols.append(col)
            col += width(ch)
        return cols
    rows, cur = [], []
    for l in lines[1:-1]:
        if l[:1] in ("├", "╟", "╠", "┝", "┠", "┣") or (l and l[0] in VBAR and
                                                      set(l) <= BOX | {" "}
                                                      and "─" in l):
            if cur:
                rows.append(cur)
            cur = []
            continue
        if not l or l[0] not in VBAR or width(l) != total:
            return None
        cur.append(l)
    if cur:
        rows.append(cur)
    if not rows:
        return None
    allbars = sorted(set(c for r in rows for l in r for c in bars(l)))
    if not allbars or allbars[0] != 0 or allbars[-1] != total - 1:
        return None
    # Inner boxes (a diagram, not a table) show as corners inside
    for r in rows:
        for l in r:
            if any(ch in "┌┐└┘├┤┬┴┼" for ch in l[1:-1]):
                return None
    out = ['<table class="box">']
    for r in rows:
        rowbars = set(bars(r[0]))
        for l in r[1:]:
            rowbars &= set(bars(l))
        cuts = [c for c in allbars if c in rowbars]
        if cuts[0] != 0 or cuts[-1] != total - 1:
            return None
        spans = []
        for a, b in zip(cuts, cuts[1:]):
            spans.append(sum(1 for c in allbars if a <= c < b))
        texts = [[] for _ in spans]
        for l in r:
            parts = cells_of(l, cuts)[1:-1]
            for k, p in enumerate(parts):
                texts[k].append(p.strip())
        out.append("<tr>")
        for k, span in enumerate(spans):
            body = "<br>".join(linker.link_text(t) for t in texts[k] if t)
            attr = ' colspan="%d"' % span if span > 1 else ""
            out.append("<td%s>%s</td>" % (attr, body))
        out.append("</tr>")
    out.append("</table>")
    return "".join(out)


def grid_pre(lines):
    """Pre-formatted text where each character keeps its cell width, so
    that pictures drawn with line characters stay aligned in any font"""
    out = ['<pre class="grid">']
    for l in lines:
        row = []
        for ch in l.rstrip():
            w = width(ch)
            if ch == " ":
                row.append('<i> </i>')
            else:
                row.append('<i%s>%s</i>' % (' class="w"' if w == 2 else "",
                                            esc(ch)))
        out.append("".join(row) + "\n")
    out.append("</pre>")
    return "".join(out)


def render_box(lines, linker):
    t = box_table(lines, linker)
    if t:
        return t
    # A single box around some text: a framed note
    inner = [l.strip() for l in lines[1:-1]]
    if (len(lines) >= 3 and all(l[:1] in VBAR and l[-1:] in VBAR
                                for l in inner)
            and not any(ch in "┌┐└┘├┤┬┴┼─" for l in inner for ch in l[1:-1])):
        body = " ".join(l[1:-1].strip() for l in inner)
        return '<div class="note">%s</div>' % linker.link_text(body)
    return grid_pre(lines)


def is_hr(line):
    return set(line.strip()) == {"□"}


def is_mdtable(line):
    s = line.strip()
    return len(s) > 1 and s.startswith("|") and s.endswith("|")


def md_table(lines, linker, here):
    """Tables written for the port: | a | b |, the first line is the head"""
    out = ['<table class="box">']
    for l in lines:
        out.append("<tr>")
        for c in l.strip()[1:-1].split("|"):
            parts = [linker.link_text(p.strip(), here)
                     for p in c.split("<br>")]
            out.append("<td>%s</td>" % "<br>".join(parts))
        out.append("</tr>")
    out.append("</table>")
    return "".join(out)


def is_special(line):
    return is_box(line) or is_mdtable(line) or is_hr(line)


def is_code(line, in_example):
    if line.startswith("    ") and line.strip():
        return True
    if in_example and re.match(r"^\s*(#|/\*|\}|\{)", line):
        return True
    return False


def is_list(line):
    s = line.lstrip()
    if not s:
        return False
    if line.startswith(" "):
        return True
    if s[0] in BULLET:
        return True
    if re.match(r"^(\(\d+\)|\d+\)|\d+\.\s|[a-z]\)\s|o\s|-\s|⇒)", s):
        return True
    return False


def join_prose(lines):
    text = ""
    for l in lines:
        if not text:
            text = l.rstrip()
            last = l
            continue
        # A line wider than the original page is a whole paragraph written
        # for the port (portdata.py): it neither continues nor is continued
        # (portdata.py ends such a line with a space or a backslash when it
        # is to be continued, with or without a space)
        if last.endswith("\\"):
            text = text[:-1] + l.strip()
        elif last.endswith(" "):
            text += " " + l.strip()
        elif width(l.rstrip()) > PARAWIDTH or width(last.rstrip()) > PARAWIDTH:
            text += "\n" + l.strip()
        elif width(last.rstrip()) >= WRAPWIDTH:
            # A sentence that ended right at the end of the line lost the
            # space after it
            if re.search(r"[.!?]$", last.rstrip()):
                text += " "
            text += l.strip()
        else:
            text += "\n" + l.strip()
        last = l
    return text


def render_lines(lines, linker, here, kind=""):
    """General text: paragraphs, lists, code, tables"""
    out = []
    i, n = 0, len(lines)
    example = kind == "사용 예"
    while i < n:
        l = lines[i]
        if not l.strip():
            i += 1
            continue
        if is_hr(l):
            out.append("<hr>")
            i += 1
            continue
        if is_mdtable(l):
            j = i
            while j < n and is_mdtable(lines[j]):
                j += 1
            out.append(md_table(lines[i:j], linker, here))
            i = j
            continue
        if is_box(l):
            j = i
            while j < n and is_box(lines[j]):
                j += 1
            out.append(render_box(lines[i:j], linker))
            i = j
            continue
        if is_code(l, example):
            j = i
            while j < n and (is_code(lines[j], example) or
                             (not lines[j].strip() and j + 1 < n and
                              is_code(lines[j + 1], example))):
                j += 1
            block = lines[i:j]
            ind = min(len(b) - len(b.lstrip()) for b in block if b.strip())
            block = [b[ind:] for b in block]
            if all(b.strip() == "" or b.startswith(" ") is False or True
                   for b in block) and not example and not any(
                       re.search(r"[;{}()=]", b) for b in block):
                # Indented text that is not code: keep the lines
                out.append('<div class="lines">%s</div>' %
                           "\n".join(linker.link_text(b, here) for b in block))
            else:
                out.append('<pre class="code">%s</pre>' %
                           "\n".join(linker.link_text(b, here) for b in block))
            i = j
            continue
        if is_list(l):
            j = i + 1
            while j < n and lines[j].strip() and not is_special(lines[j]) and \
                    (is_list(lines[j]) or width(lines[j - 1].rstrip()) >=
                     WRAPWIDTH):
                if is_code(lines[j], example) and not lines[j].startswith(
                        "     "):
                    break
                j += 1
            out.append('<div class="lines">%s</div>' % "\n".join(
                linker.link_text(b.rstrip(), here) for b in lines[i:j]))
            i = j
            continue
        j = i + 1
        while j < n and lines[j].strip() and not is_special(lines[j]) and \
                not is_list(lines[j]) and not is_code(lines[j], example):
            j += 1
        text = join_prose(lines[i:j])
        for para in text.split("\n"):
            out.append("<p>%s</p>" % linker.link_text(para, here))
        i = j
    return "\n".join(out)


def render_entry(e, linker, here):
    out = []
    for name, lines in e["sections"]:
        if not lines:
            continue
        cls = {"DJGPP 판": " port"}.get(name, "")
        out.append('<div class="sec%s">' % cls)
        if name:
            out.append('<h4>%s</h4>' % esc(name))
        if name == "문법":
            out.append('<pre class="syntax">%s</pre>' % "\n".join(
                linker.link_text(l.rstrip(), here) for l in lines))
        elif name == "헤더":
            out.append('<p class="hdr">%s</p>' % esc(" ".join(
                l.strip() for l in lines)))
        elif name.startswith("관련"):
            out.append('<p class="rel">%s</p>' % linker.link_text(
                " ".join(l.strip() for l in lines), here))
        else:
            out.append(render_lines(lines, linker, here, name))
        out.append("</div>")
    return "\n".join(out)


def plain(e):
    parts = [e["title"]]
    for name, lines in e["sections"]:
        parts.append(name)
        parts.append(" ".join(l.strip() for l in lines if l.strip()
                              and not is_box(l) or "│" in l))
    t = " ".join(parts)
    t = re.sub(r"[─━═┌┐└┘├┤┬┴┼│□|]+|<br>", " ", t)
    return re.sub(r"\s+", " ", t)


# --- pages -------------------------------------------------------------

def page(title, body, toc, current, extra_head=""):
    nav = []
    for href, label, cls in toc:
        c = ' class="cur"' if href == current else ""
        nav.append('<li class="%s"><a href="%s"%s>%s</a></li>' %
                   (cls, href, c, esc(label)))
    return """<!DOCTYPE html>
<html lang="ko">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>%s - 한라프로 3.0 DJGPP 판</title>
<link rel="stylesheet" href="doc.css">
%s</head>
<body>
<header class="top">
<a class="home" href="index.html">한라프로 3.0 <small>DJGPP 판</small></a>
<div class="search"><input id="q" type="search" placeholder="함수, 변수, 상수, 낱말 찾기 (/ 누르기)" autocomplete="off"><div id="results"></div></div>
</header>
<div class="wrap">
<nav class="side"><ul>%s</ul></nav>
<main>
%s
</main>
</div>
<script src="search.js"></script>
<script src="doc.js"></script>
</body>
</html>
""" % (esc(title), extra_head, "\n".join(nav), body)


def main():
    linker = Linker()
    index = []
    built = []
    toc = [("index.html", "차례", "top")]
    for page_name, title in GUIDES:
        toc.append(("%s.html" % page_name, title, "guide"))
    for key, title, entitle, numbers in PARTS:
        toc.append(("%s.html" % key, title, "part"))
    toc.append(("names.html", "찾아보기", "top"))

    # Parse all parts first so that every page can link to every entry
    parts = []
    for key, title, entitle, numbers in PARTS:
        lines = read_part_lines(numbers)
        lines = portedit.edit_part(key, lines)
        chapters = parse_part(lines, title, entitle)
        portedit.edit_entries(key, chapters)
        used = set()
        for ch in chapters:
            ch["anchor"] = anchor_of("ch" + ch["title"][:4], used)
            for e in ch["entries"]:
                e["anchor"] = anchor_of(e["title"], used)
                href = "%s.html#%s" % (key, e["anchor"])
                e["href"] = href
                bare = e["title"].rstrip(".").strip()
                if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", bare) \
                        and not e["title"].endswith("..."):
                    linker.add(bare, href, strong=True)
                syn = [l for n, ls in e["sections"] if n == "문법" for l in ls]
                e["names"] = sorted(syntax_names(syn) |
                                    ({bare} if re.fullmatch(r"\w+", bare)
                                     and "..." not in e["title"]
                                     else set()))
                for nm in e["names"]:
                    linker.add(nm, href)
        parts.append((key, title, entitle, chapters))

    for key, title, entitle, chapters in parts:
        body = ['<h1>%s <small>%s</small></h1>' % (esc(title), esc(entitle))]
        body.append('<div class="toc"><ul>')
        for ch in chapters:
            body.append('<li><a href="#%s">%s</a><ul class="names">' %
                        (ch["anchor"], esc(ch["title"])))
            for e in ch["entries"]:
                body.append('<li><a href="#%s">%s</a></li>' %
                            (e["anchor"], esc(e["title"])))
            body.append("</ul></li>")
        body.append("</ul></div>")
        for ch in chapters:
            body.append('<h2 id="%s">%s</h2>' % (ch["anchor"],
                                                 esc(ch["title"])))
            if any(l.strip() for l in ch["intro"]):
                body.append(render_lines(ch["intro"], linker, None))
            for e in ch["entries"]:
                here = e["href"]
                body.append('<section class="entry" id="%s">' % e["anchor"])
                body.append('<h3>%s</h3>' % esc(e["title"]))
                body.append(render_entry(e, linker, here))
                body.append("</section>")
                summary = ""
                for n, ls in e["sections"]:
                    if n == "기능":
                        summary = " ".join(l.strip() for l in ls)
                        break
                index.append({"t": e["title"], "h": e["href"],
                              "p": title, "n": e["names"],
                              "s": summary, "x": plain(e)})
        name = "%s.html" % key
        with open(os.path.join(DOC, name), "w", encoding="utf-8",
                  newline="\n") as f:
            f.write(page(title, "\n".join(body), toc, name))
        built.append(name)

    # Guide pages
    for page_name, title in GUIDES:
        src = os.path.join(PAGES, page_name + ".html")
        body = open(src, encoding="utf-8").read()
        name = page_name + ".html"
        with open(os.path.join(DOC, name), "w", encoding="utf-8",
                  newline="\n") as f:
            f.write(page(title, body, toc, name))
        text = re.sub(r"<[^>]+>", " ", body)
        for m in re.finditer(r'<h2 id="([^"]+)">(.*?)</h2>(.*?)(?=<h2|\Z)',
                             body, re.S):
            index.append({"t": re.sub(r"<[^>]+>", "", m.group(2)),
                          "h": "%s#%s" % (name, m.group(1)), "p": title,
                          "n": [], "s": "",
                          "x": re.sub(r"\s+", " ", html.unescape(
                              re.sub(r"<[^>]+>", " ", m.group(3))))})
        built.append(name)

    # Names: every entry and every name in a syntax section, by letter
    names = {}
    for item in index:
        if item["h"].split(".html")[0] in [g[0] for g in GUIDES]:
            continue
        names.setdefault(item["t"], item["h"])
        for nm in item["n"]:
            names.setdefault(nm, item["h"])

    def sortkey(s):
        k = s.lstrip("_.").lower()
        return (0 if re.match(r"[가-힣]", k) else 1, k)
    groups = {}
    for nm in sorted(names, key=sortkey):
        k = nm.lstrip("_.")[:1].upper()
        if re.match(r"[가-힣]", k):
            k = "ㄱ~ㅎ"
        elif not k.isalpha():
            k = "..."
        groups.setdefault(k, []).append(nm)
    body = ['<h1>찾아보기 <small>Index</small></h1>',
            '<p class="keys">%s</p>' % " ".join(
                '<a href="#k%d">%s</a>' % (i, esc(k))
                for i, k in enumerate(groups))]
    for i, (k, nms) in enumerate(groups.items()):
        body.append('<h2 id="k%d">%s</h2><ul class="index">' % (i, esc(k)))
        for nm in nms:
            body.append('<li><a href="%s">%s</a></li>' % (names[nm], esc(nm)))
        body.append("</ul>")
    with open(os.path.join(DOC, "names.html"), "w", encoding="utf-8",
              newline="\n") as f:
        f.write(page("찾아보기", "\n".join(body), toc, "names.html"))

    # Contents
    body = [open(os.path.join(PAGES, "index.html"), encoding="utf-8").read()]
    body.append('<h2>차례</h2><ul class="contents">')
    for page_name, title in GUIDES:
        body.append('<li><a href="%s.html">%s</a></li>' % (page_name,
                                                          esc(title)))
    for key, title, entitle, chapters in parts:
        body.append('<li><a href="%s.html">%s</a> <small>%s</small><ul>' %
                    (key, esc(title), esc(entitle)))
        for ch in chapters:
            body.append('<li><a href="%s.html#%s">%s</a></li>' %
                        (key, ch["anchor"], esc(ch["title"])))
        body.append("</ul></li>")
    body.append('<li><a href="names.html">찾아보기</a></li></ul>')
    with open(os.path.join(DOC, "index.html"), "w", encoding="utf-8",
              newline="\n") as f:
        f.write(page("차례", "\n".join(body), toc, "index.html"))

    with open(os.path.join(DOC, "search.js"), "w", encoding="utf-8",
              newline="\n") as f:
        f.write("window.HLDOC = ")
        json.dump(index, f, ensure_ascii=False, separators=(",", ":"))
        f.write(";\n")
    print("%d pages, %d entries in the index" % (len(built) + 2, len(index)))


if __name__ == "__main__":
    main()
