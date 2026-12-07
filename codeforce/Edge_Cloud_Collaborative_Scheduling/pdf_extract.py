# -*- coding: utf-8 -*-
"""Robust PDF text extractor using the xref table (stdlib only)."""
import re, zlib, sys, io

sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8", errors="replace")

OUT = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\problem_statement.txt"

PATH = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\Problem - A - Codeforces.pdf"
data = open(PATH, "rb").read()

# ---------- 1. xref -> object offsets ----------
t = data.rfind(b"trailer")
startxref = int(re.search(rb"startxref\s+(\d+)", data[t:]).group(1))
m = re.match(rb"xref\r?\n(\d+) (\d+)", data[startxref:])
if m:
    first, count = int(m.group(1)), int(m.group(2))
    lines = data[m.end():].split(b"\n")
    offsets = {}
    entries = []
    for line in lines:
        line = line.strip()
        if re.match(rb"^\d{10} \d{5} [nf]$", line):
            entries.append(line)
    for i, e in enumerate(entries):
        off = int(e[:10])
        free = e.endswith(b"f")
        if not free:
            offsets[first + i] = off
else:
    raise SystemExit("xref stream not supported")

# ---------- 2. value parser ----------
class Parser:
    def __init__(self, d):
        self.d = d
        self.i = 0
    def skip(self):
        while self.i < len(self.d) and self.d[self.i] in b" \t\r\n\0":
            self.i += 1
    def parse(self):
        self.skip()
        if self.i >= len(self.d):
            return None
        c = self.d[self.i]
        if c == 0x2F:
            j = self.i + 1
            while j < len(self.d) and self.d[j] not in b"\t\r\n\0<>[]()/ ":
                j += 1
            name = self.d[self.i+1:j].decode("latin-1")
            self.i = j
            return ("name", name)
        if c == 0x28:
            depth = 1; j = self.i + 1
            while j < len(self.d) and depth:
                if self.d[j] == 0x5C:
                    j += 2; continue
                if self.d[j] == 0x28: depth += 1
                elif self.d[j] == 0x29: depth -= 1
                j += 1
            raw = self.d[self.i+1:j-1]
            self.i = j
            out = bytearray(); k = 0
            while k < len(raw):
                if raw[k] == 0x5C and k + 1 < len(raw):
                    n = raw[k+1]
                    mp = {ord('n'):10, ord('r'):13, ord('t'):9, ord('b'):8,
                          ord('f'):12, ord('('):40, ord(')'):41, ord('\\'):92}
                    if n in mp: out.append(mp[n]); k += 2
                    elif 48 <= n <= 55:
                        octv = bytes([n]); k += 2
                        for _ in range(2):
                            if k < len(raw) and 48 <= raw[k] <= 55:
                                octv += bytes([raw[k]]); k += 1
                        out.append(int(octv, 8))
                    else:
                        out.append(n); k += 2
                else:
                    out.append(raw[k]); k += 1
            return ("str", bytes(out))
        if c == 0x3C:
            if self.d[self.i+1:self.i+2] == b"<":
                self.i += 2
                d = {}
                while True:
                    self.skip()
                    if self.d[self.i:self.i+2] == b">>":
                        self.i += 2
                        break
                    key = self.parse()
                    if key is None or key[0] != "name":
                        break
                    val = self.parse()
                    if val is None:
                        break
                    d[key[1]] = val
                return ("dict", d)
            j = self.d.find(b">", self.i)
            hx = self.d[self.i+1:j]
            self.i = j + 1
            return ("str", bytes.fromhex(hx.decode("latin-1")))
        if c == 0x5B:
            self.i += 1
            arr = []
            while True:
                self.skip()
                if self.i < len(self.d) and self.d[self.i] == 0x5D:
                    self.i += 1
                    break
                v = self.parse()
                if v is None:
                    break
                arr.append(v)
            return ("arr", arr)
        if c in b"+-.0123456789":
            j = self.i
            while j < len(self.d) and self.d[j] in b"+-.0123456789eE":
                j += 1
            tok = self.d[self.i:j]
            self.i = j
            self.skip()
            # indirect ref: NUM 0 R  (second number must be followed by R)
            m2 = re.match(rb"(\d+)\s+R", self.d[self.i:])
            if m2:
                self.i += m2.end()
                return ("ref", int(tok))
            if b"." in tok or b"e" in tok or b"E" in tok:
                return ("num", float(tok))
            return ("num", int(tok))
        return None

# ---------- 3. load objects ----------
def load_object(num):
    off = offsets[num]
    # header: "N G obj"
    hm = re.match(rb"(\d+)\s+(\d+)\s+obj\b", data[off:])
    p = off + hm.end()
    seg_end = data.find(b"endobj", p)
    seg = data[p:seg_end]
    sm = re.search(rb"stream\r?\n", seg)
    if sm:
        dict_part = seg[:sm.start()]
        p2 = Parser(dict_part)
        val = p2.parse()
        length = None
        if val and val[0] == "dict":
            lv = val[1].get("Length")
            if lv and lv[0] == "num":
                length = int(lv[1])
            elif lv and lv[0] == "ref":
                rv = load_object(lv[1])
                if rv and rv[0] == "num":
                    length = int(rv[1])
        if length is None:
            return val
        return (val, seg[sm.end():sm.end()+length])
    p2 = Parser(seg)
    return p2.parse()

objs = {}
for num in offsets:
    try:
        objs[num] = load_object(num)
    except Exception:
        objs[num] = None

# ---------- 4. ToUnicode CMaps ----------
def parse_cmap(stream):
    mapping = {}
    try:
        txt = zlib.decompress(stream).decode("latin-1", "replace")
    except Exception:
        txt = stream.decode("latin-1", "replace")
    for bf in re.finditer(r"beginbfchar(.*?)endbfchar", txt, re.S):
        for src, dst in re.findall(r"<([0-9a-fA-F]+)>\s*<([0-9a-fA-F]+)>", bf.group(1)):
            code = int(src, 16)
            dbytes = bytes.fromhex(dst)
            chars = []
            for i in range(0, len(dbytes), 2):
                u = int.from_bytes(dbytes[i:i+2], "big")
                if u: chars.append(chr(u))
            mapping[code] = "".join(chars)
    for br in re.finditer(r"beginbfrange(.*?)endbfrange", txt, re.S):
        for lo_s, hi_s, dst_s in re.findall(
                r"<([0-9a-fA-F]+)>\s*<([0-9a-fA-F]+)>\s*<([0-9a-fA-F]+)>", br.group(1)):
            lo, hi, dst = int(lo_s, 16), int(hi_s, 16), int(dst_s, 16)
            for c in range(lo, hi + 1):
                mapping[c] = chr(dst + (c - lo))
    return mapping

def is_stream_obj(v):
    return isinstance(v, tuple) and len(v) == 2 and v[0] and v[0][0] == "dict"

cmaps = {}
for num, v in objs.items():
    if v and v[0] == "dict":
        tu = v[1].get("ToUnicode")
        if tu and tu[0] == "ref":
            tgt = objs.get(tu[1])
            if is_stream_obj(tgt):
                cmaps[num] = parse_cmap(tgt[1])
print("fonts with ToUnicode:", len(cmaps))

# ---------- 5. pages ----------
pages = [num for num, v in objs.items()
         if v and v[0] == "dict" and v[1].get("Type") == ("name", "Page")]
print("pages:", pages)

def get_stream(num):
    v = objs.get(num)
    if is_stream_obj(v):
        try:
            return zlib.decompress(v[1])
        except Exception:
            return v[1]
    return None

# ---------- 6. text extraction ----------
def render(raw, cmap):
    out = []
    if cmap:
        has_wide = any(k >= 256 for k in cmap)
        i = 0
        while i < len(raw):
            if has_wide and i + 1 < len(raw) and int.from_bytes(raw[i:i+2], "big") in cmap:
                out.append(cmap[int.from_bytes(raw[i:i+2], "big")]); i += 2
            elif raw[i] == 0 and i + 1 < len(raw) and raw[i+1] in cmap:
                out.append(cmap[raw[i+1]]); i += 2
            elif raw[i] in cmap:
                out.append(cmap[raw[i]]); i += 1
            else:
                out.append(chr(raw[i])); i += 1
    else:
        out.append(raw.decode("latin-1", "replace"))
    return "".join(out)

def extract(content, font_cmaps):
    """Tokenize a content stream and pull out Tj/TJ text runs."""
    # content tokenizer: never returns None before EOF; unknown bytes -> ('op', bytes)
    def tokens():
        i, n = 0, len(content)
        while i < n:
            c = content[i]
            if c in b" \t\r\n\0":
                i += 1
            elif c == 0x28:  # (literal string)
                depth = 1; j = i + 1
                while j < n and depth:
                    if content[j] == 0x5C:
                        j += 2; continue
                    if content[j] == 0x28: depth += 1
                    elif content[j] == 0x29: depth -= 1
                    j += 1
                raw = content[i+1:j-1]
                out = bytearray(); k = 0
                while k < len(raw):
                    if raw[k] == 0x5C and k + 1 < len(raw):
                        ch = raw[k+1]
                        mp = {ord('n'):10, ord('r'):13, ord('t'):9, ord('b'):8,
                              ord('f'):12, ord('('):40, ord(')'):41, ord('\\'):92}
                        if ch in mp: out.append(mp[ch]); k += 2
                        elif 48 <= ch <= 55:
                            octv = bytes([ch]); k += 2
                            for _ in range(2):
                                if k < len(raw) and 48 <= raw[k] <= 55:
                                    octv += bytes([raw[k]]); k += 1
                            out.append(int(octv, 8))
                        else:
                            out.append(ch); k += 2
                    else:
                        out.append(raw[k]); k += 1
                yield ("str", bytes(out))
                i = j
            elif c == 0x3C:  # <hex> or <<dict>> (dicts rare in content)
                if content[i+1:i+2] == b"<":
                    j = content.find(b">>", i)
                    if j == -1: j = n - 1
                    yield ("dict", content[i:j+2])
                    i = j + 2
                else:
                    j = content.find(b">", i)
                    if j == -1: j = n
                    try:
                        yield ("str", bytes.fromhex(content[i+1:j].decode("latin-1")))
                    except ValueError:
                        yield ("op", content[i:j+1])
                    i = j + 1
            elif c == 0x2F:  # /name
                j = i + 1
                while j < n and content[j] not in b"\t\r\n\0<>[]()/ ":
                    j += 1
                yield ("name", content[i+1:j].decode("latin-1"))
                i = j
            elif c == 0x5B:  # [array]
                depth = 1; j = i + 1
                while j < n and depth:
                    if content[j] == 0x5B: depth += 1
                    elif content[j] == 0x5D: depth -= 1
                    j += 1
                yield ("arr", content[i:j])
                i = j
            elif c in b"+-.0123456789":
                j = i
                while j < n and content[j] in b"+-.0123456789eE":
                    j += 1
                yield ("num", content[i:j])
                i = j
            else:  # operator letter or unknown byte
                j = i + 1
                while j < n and content[j] not in b" \t\r\n\0":
                    j += 1
                yield ("op", content[i:j])
                i = j

    toks = list(tokens())
    cur_cmap = {}
    lines = []
    cur = []
    def flush():
        if cur:
            lines.append("".join(cur))
            cur.clear()
    idx = 0
    nt = len(toks)
    while idx < nt:
        t = toks[idx]
        if t[0] == "op":
            op = t[1]
            if op == b"Tf":
                # previous token should be the font name
                if idx >= 1 and toks[idx-1][0] == "name":
                    cur_cmap = font_cmaps.get(toks[idx-1][1], {})
            elif op in (b"Td", b"TD", b"T*", b"Tm", b"BT", b"ET"):
                flush()
        elif t[0] == "str":
            nxt = toks[idx+1] if idx + 1 < nt else None
            if nxt and nxt[0] == "op" and nxt[1] in (b"Tj", b"'"):
                cur.append(render(t[1], cur_cmap))
                if nxt[1] == b"'":
                    flush()
        elif t[0] == "arr":
            nxt = toks[idx+1] if idx + 1 < nt else None
            if nxt and nxt[0] == "op" and nxt[1] == b"TJ":
                inner = t[1][1:-1]
                for sm in re.finditer(rb"\((?:[^()\\]|\\.)*\)", inner):
                    cur.append(render(sm.group(0)[1:-1].replace(b"\\(", b"(").replace(b"\\)", b")"), cur_cmap))
                for hm in re.finditer(rb"<([0-9a-fA-F]+)>", inner):
                    cur.append(render(bytes.fromhex(hm.group(1).decode()), cur_cmap))
        idx += 1
    flush()
    return lines

out_pages = []
buf = []
for pnum in pages:
    v = objs[pnum]
    d = v[1]
    fonts = {}
    res = d.get("Resources")
    if res and res[0] == "dict":
        fdict = res[1].get("Font")
        if fdict and fdict[0] == "dict":
            for fname, fref in fdict[1].items():
                if fref[0] == "ref":
                    fonts[fname] = fref[1]
    font_cmaps = {}
    for fname, fnum in fonts.items():
        font_cmaps[fname] = cmaps.get(fnum, {})
    contents = []
    ct = d.get("Contents")
    if ct:
        if ct[0] == "ref":
            s = get_stream(ct[1])
            if s: contents.append(s)
        elif ct[0] == "arr":
            for item in ct[1]:
                if item[0] == "ref":
                    s = get_stream(item[1])
                    if s: contents.append(s)
    page_lines = []
    for c in contents:
        page_lines.extend(extract(c, font_cmaps))
    out_pages.append((pnum, page_lines))
    buf.append(f"\n========== PAGE {pnum} ==========")
    buf.append("\n".join(page_lines))
    print(f"\n========== PAGE {pnum} ==========")
    print("\n".join(page_lines))

with open(OUT, "w", encoding="utf-8") as f:
    f.write("\n".join(buf))
print("\n[saved to]", OUT)
