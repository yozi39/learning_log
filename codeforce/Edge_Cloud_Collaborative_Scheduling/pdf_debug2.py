# -*- coding: utf-8 -*-
import re, zlib

path = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\Problem - A - Codeforces.pdf"
data = open(path, "rb").read()

obj_re = re.compile(rb"(\d+)\s+(\d+)\s+obj\b")
objs = {}
for m in obj_re.finditer(data):
    num = int(m.group(1))
    start = m.end()
    endobj = data.find(b"endobj", start)
    if endobj == -1:
        continue
    seg = data[start:endobj]
    sm = re.search(rb"stream\r?\n", seg)
    if sm:
        dict_part = seg[:sm.start()]
        lm = re.search(rb"/Length\s+(\d+)\s+(\d+)\s+R", dict_part)
        direct = re.search(rb"/Length\s+(\d+)\b", dict_part)
        if lm:
            ln = int(lm.group(1))  # placeholder
            objs[num] = ("indirect_len", lm.group(1), lm.group(2))
        elif direct:
            ln = int(direct.group(1))
            objs[num] = ("stream", seg[sm.end():sm.end()+ln])
        else:
            objs[num] = ("stream_nolen", dict_part[:100])
    else:
        objs[num] = ("plain", seg[:200])

for n in (1644, 1648, 70, 4):
    print(n, "->", objs.get(n, "MISSING"))
