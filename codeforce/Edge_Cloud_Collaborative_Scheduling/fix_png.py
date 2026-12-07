# -*- coding: utf-8 -*-
"""Rewrite RGB raws as valid PNGs (with per-scanline filter bytes), then upscale."""
import zlib, struct, os

d = r"D:\code_c\codeforce\Edge_Cloud_Collaborative_Scheduling\pdf_images"

def rgb_to_png(raw, W, H, dst):
    def chunk(tag, payload):
        c = struct.pack(">I", len(payload)) + tag + payload
        return c + struct.pack(">I", zlib.crc32(tag + payload) & 0xffffffff)
    stride = W * 3
    filtered = bytearray()
    for y in range(H):
        filtered.append(0)
        filtered += raw[y * stride:(y + 1) * stride]
    ihdr = struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0)
    png = (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr)
           + chunk(b"IDAT", zlib.compress(bytes(filtered))) + chunk(b"IEND", b""))
    open(dst, "wb").write(png)

sizes = {6: (555, 130), 66: (3072, 998), 68: (1200, 675), 74: (1300, 616),
         78: (3072, 1382), 88: (2304, 1008), 101: (100, 100)}
for num, (W, H) in sizes.items():
    p = os.path.join(d, f"img_{num}_{W}x{H}_DeviceGray.raw")
    if not os.path.exists(p):
        continue
    raw = open(p, "rb").read()[: W * H * 3]
    rgb_to_png(raw, W, H, os.path.join(d, f"img_{num}_rgb.png"))
    print("fixed", num)

# upscale 88 to 2x with PIL (nearest is fine, or LANCZOS)
try:
    from PIL import Image
    for num, scale in ((88, 2), (78, 2)):
        src = os.path.join(d, f"img_{num}_rgb.png")
        im = Image.open(src)
        im2 = im.resize((im.width * scale, im.height * scale), Image.LANCZOS)
        im2.save(os.path.join(d, f"img_{num}_x{scale}.png"))
        print("upscaled", num)
except Exception as e:
    print("PIL err:", e)
