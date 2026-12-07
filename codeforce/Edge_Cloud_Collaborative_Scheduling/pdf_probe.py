# -*- coding: utf-8 -*-
"""Minimal PDF structure probe: count objects/streams/images/CMaps, page list."""
import re, sys, zlib

path = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\Problem - A - Codeforces.pdf"
data = open(path, "rb").read()
print("file size:", len(data))

# locate objects
obj_re = re.compile(rb"(\d+)\s+(\d+)\s+obj\b")
objs = {}
for m in obj_re.finditer(data):
    num = int(m.group(1))
    start = m.end()
    # find either 'stream' or 'endobj'
    endobj = data.find(b"endobj", start)
    if endobj == -1:
        continue
    seg = data[start:endobj]
    sm = re.search(rb"stream\r?\n", seg)
    stream_data = None
    dict_part = seg
    if sm:
        dict_part = seg[:sm.start()]
        # skip stream data: need Length from dict
        lm = re.search(rb"/Length\s+(\d+)", dict_part)
        if lm:
            ln = int(lm.group(1))
            sstart = sm.end()
            stream_data = seg[sstart:sstart+ln]
    objs[num] = (dict_part, stream_data)

print("total objects:", len(objs))

# check page tree
def get_dict(dict_part):
    # rough: find /Type /X, /Filter, /Subtype, /Width, /Height
    d = {}
    for k in [b"Type", b"Subtype", b"Filter", b"Width", b"Height", b"ToUnicode",
              b"Length", b"Contents", b"Resources", b"Parent", b"Kids", b"Count"]:
        m = re.search(rb"/" + k + rb"\s+([^\s/<>\[\]()]+)", dict_part)
        if m:
            d[k.decode()] = m.group(1).decode()
    return d

pages = []
images = 0
cmaps = 0
filters = {}
for num, (dp, sd) in objs.items():
    d = get_dict(dp)
    if d.get("Type") == "/Page":
        pages.append(num)
    if d.get("Subtype") == "/Image":
        images += 1
    if b"ToUnicode" in dp:
        cmaps += 1
    if sd is not None:
        f = d.get("Filter", "?")
        filters[f] = filters.get(f, 0) + 1

print("pages:", pages)
print("images:", images)
print("ToUnicode CMaps:", cmaps)
print("stream filters:", filters)

# try decompressing one content stream to see text operators
for num, (dp, sd) in objs.items():
    if sd is not None and b"/Type /Page" in dp and b"/Contents" in dp:
        try:
            raw = zlib.decompress(sd)
        except Exception as e:
            continue
        print("\n--- page obj", num, "content stream head ---")
        print(raw[:600])
        break
