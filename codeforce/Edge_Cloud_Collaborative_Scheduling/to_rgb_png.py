# -*- coding: utf-8 -*-
"""Re-convert extracted raw images as RGB PNGs (ColorSpace is ICCBased/N=3)."""
import zlib, struct, os, glob

d = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\pdf_images"

def rgb_to_png(raw, W, H, dst):
    def chunk(tag, payload):
        c = struct.pack(">I", len(payload)) + tag + payload
        return c + struct.pack(">I", zlib.crc32(tag + payload) & 0xffffffff)
    ihdr = struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0)
    png = (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr)
           + chunk(b"IDAT", zlib.compress(raw)) + chunk(b"IEND", b""))
    open(dst, "wb").write(png)

sizes = {6: (555, 130), 66: (3072, 998), 68: (1200, 675), 74: (1300, 616),
         78: (3072, 1382), 88: (2304, 1008), 101: (100, 100)}
for num, (W, H) in sizes.items():
    p = os.path.join(d, f"img_{num}_{W}x{H}_DeviceGray.raw")
    if not os.path.exists(p):
        continue
    raw = open(p, "rb").read()[: W * H * 3]
    out = os.path.join(d, f"img_{num}_rgb.png")
    rgb_to_png(raw, W, H, out)
    print("converted", os.path.basename(out))
