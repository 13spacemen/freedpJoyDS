"""Turns the PNGs in gfx/ into the numbers that src/gfx.h includes, as part of the build (build.py calls convert()).

Pictures (gfx/icons, gfx/unused): devkitPro's grit does the work, with the options in gfx/picture.grit.
Fonts (gfx/fonts): NAME.png is a black and white sheet of 8x16 cells, 16 in a row; NAME.json has the width of each glyph. In the
program a glyph is 17 halfwords: its width, then for each of the 8 columns the upper and the lower 8 pixels (lowest bit on top).
"""
import glob, json, os, struct, subprocess, zlib

def read_png(path):
    """the rows of a non-interlaced PNG, one tuple of samples per pixel (palette indices are looked up)"""
    b = open(path, "rb").read()
    assert b[:8] == b"\x89PNG\r\n\x1a\n", path
    i, data, palette = 8, b"", None
    while i < len(b):
        n, kind = struct.unpack(">I4s", b[i:i + 8]); d = b[i + 8:i + 8 + n]; i += n + 12
        if kind == b"IHDR": w, h, depth, colour, _, _, interlaced = struct.unpack(">IIBBBBB", d)
        elif kind == b"PLTE": palette = [tuple(d[k:k + 3]) for k in range(0, n, 3)]
        elif kind == b"IDAT": data += d
    assert not interlaced and depth <= 8, f"{path}: save it without interlacing, 8 bits a channel at most"
    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[colour]
    raw, stride, bpp = zlib.decompress(data), (w * channels * depth + 7) // 8, max(1, channels * depth // 8)
    rows, last = [], bytearray(stride)
    for y in range(h):
        kind, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for x in range(stride):
            a, up, c = line[x - bpp] if x >= bpp else 0, last[x], last[x - bpp] if x >= bpp else 0
            if kind == 4: p = a + up - c; pred = min((abs(p - a), 0, a), (abs(p - up), 1, up), (abs(p - c), 2, c))[2]
            else: pred = (0, a, up, (a + up) // 2)[kind]
            line[x] = (line[x] + pred) & 255
        last = line
        s = [line[k * depth // 8] >> (8 - depth - k * depth % 8) & (1 << depth) - 1 for k in range(w * channels)]
        rows.append([palette[v] if colour == 3 else (v * 255 // ((1 << depth) - 1),) for v in s] if channels == 1 else [tuple(s[k:k + channels]) for k in range(0, len(s), channels)])
    return rows

def picture(path, options, base, grit):
    r = subprocess.run([grit, path, "-ff" + options, "-ftb", "-fh!", "-o" + base], capture_output=True, text=True)
    if r.returncode: raise SystemExit(f"grit: {path}\n{r.stdout}{r.stderr}")
    b = open(base + ".img.bin", "rb").read()
    return struct.unpack(f"<{len(b) // 2}H", b)

def font(path, *_):
    rows, widths, out = read_png(path), json.load(open(path[:-4] + ".json"))["glyphWidths"], []
    for g, width in enumerate(widths):
        x0, y0 = g % 16 * 8, g // 16 * 16
        on = lambda x, y: rows[y0 + y][x0 + x][0] > 127
        out.append(width)
        for x in range(8):
            for half in (0, 8): out.append(sum(on(x, half + b) << b for b in range(8)))
    return out

def convert(folder, out, grit, pool_map=map):
    """writes OUT/NAME.inc for every picture and font that changed"""
    options = os.path.join(folder, "picture.grit")

    def one(job):
        make, path = job
        base = os.path.join(out, os.path.basename(path)[:-4])
        needs = [p for p in (path, path[:-4] + ".json", options, __file__) if os.path.exists(p)]
        if os.path.exists(base + ".inc") and os.path.getmtime(base + ".inc") > max(map(os.path.getmtime, needs)): return
        v = make(path, options, base, grit)
        with open(base + ".inc", "w") as f: f.write(",\n".join(", ".join(f"0x{x:04X}" for x in v[i:i + 16]) for i in range(0, len(v), 16)) + "\n")

    files = lambda d: sorted(glob.glob(os.path.join(folder, d, "*.png")))
    list(pool_map(one, [(picture, p) for p in files("icons") + files("unused")] + [(font, p) for p in files("fonts")]))
