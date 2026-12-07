# -*- coding: utf-8 -*-
import re, zlib

path = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\Problem - A - Codeforces.pdf"
data = open(path, "rb").read()

obj_re = re.compile(rb"(\d+)\s+(\d+)\s+obj\b")
count = 0
for m in obj_re.finditer(data):
    num = int(m.group(1))
    if num not in (1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 65):
        continue
    start = m.end()
    endobj = data.find(b"endobj", start)
    seg = data[start:endobj]
    sm = re.search(rb"stream\r?\n", seg)
    print(f"--- obj {num}: len={len(seg)}, stream={'Y' if sm else 'N'}")
    if sm:
        head = seg[:sm.start()]
        print("   dict head:", head[:400])
    else:
        print("   raw:", seg[:300])
    count += 1
    if count > 12:
        break

# also check xref/trailer
t = data.rfind(b"trailer")
print("\ntrailer region:", data[t:t+300])
