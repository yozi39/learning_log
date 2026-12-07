# -*- coding: utf-8 -*-
"""Extract all images from the PDF (raw + basic PNG/BMP decoding of FlateDecode)."""
import re, zlib, struct, sys, os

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
        lm = re.search(rb"/Length\s+(\d+)", dict_part)
        if lm:
            ln = int(lm.group(1))
            objs[num] = (dict_part, seg[sm.end():sm.end()+ln])

outdir = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\pdf_images"
os.makedirs(outdir, exist_ok=True)

saved = []
for num, (dp, sd) in objs.items():
    w = re.search(rb"/Width\s+(\d+)", dp)
    h = re.search(rb"/Height\s+(\d+)", dp)
    cs = re.search(rb"/ColorSpace\s+([^\s/<>\[\]()]+)", dp)
    bpc = re.search(rb"/BitsPerComponent\s+(\d+)", dp)
    if not (w and h and bpc):
        continue
    W, H = int(w.group(1)), int(h.group(1))
    BPC = int(bpc.group(1))
    cname = cs.group(1).decode() if cs else "/DeviceGray"
    try:
        raw = zlib.decompress(sd)
    except Exception:
        raw = sd
    # save raw and also try to make a PGM/PPM
    base = os.path.join(outdir, f"img_{num}_{W}x{H}_{cname.replace('/','')}")
    with open(base + ".raw", "wb") as f:
        f.write(raw)
    saved.append((num, W, H, BPC, cname, len(raw)))
    # DeviceGray -> PGM
    if cname == "/DeviceGray" and BPC == 8:
        with open(base + ".pgm", "wb") as f:
            f.write(b"P5\n%d %d\n255\n" % (W, H))
            f.write(raw[:W*H])
    # DeviceRGB -> PPM
    elif cname == "/DeviceRGB" and BPC == 8:
        with open(base + ".ppm", "wb") as f:
            f.write(b"P6\n%d %d\n255\n" % (W, H))
            f.write(raw[:W*H*3])

for s in sorted(saved, key=lambda x: -x[1]*x[2]):
    print(s)
