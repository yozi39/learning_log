# -*- coding: utf-8 -*-
import re, zlib, sys
sys.path.insert(0, r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling")

# copy Parser from pdf_extract.py
exec(open(r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\pdf_extract.py", encoding="utf-8").read().split("# ---------- 1. object map ----------")[0])

path = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\Problem - A - Codeforces.pdf"
data = open(path, "rb").read()

obj_re = re.compile(rb"(\d+)\s+(\d+)\s+obj\b")
for m in obj_re.finditer(data):
    num = int(m.group(1))
    if num not in (2, 4, 10, 1644, 1648, 70, 1640):
        continue
    start = m.end()
    endobj = data.find(b"endobj", start)
    seg = data[start:endobj]
    sm = re.search(rb"stream\r?\n", seg)
    dict_part = seg[:sm.start()] if sm else seg
    p = Parser(dict_part)
    val = p.parse()
    print(f"obj {num}: parsed = {repr(val)[:300]}")
