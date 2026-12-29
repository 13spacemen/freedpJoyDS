#!/usr/bin/env python3
"""Builds edpJoyDS 0.7.1 from source, bit for bit as it was released: out/edpJoyDS.nds

usage: python build.py            fails if the result is not the released file
       python build.py --clean    removes build/ and out/

The compilers are looked for in toolchain/, or where the environment variable EDPJOY_TOOLCHAIN points. README.md says how to get them.
"""
import hashlib, os, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(ROOT, "scripts"))
import gfx

TOOLS = os.path.abspath(os.environ.get("EDPJOY_TOOLCHAIN") or os.path.join(ROOT, "toolchain"))
EXE = ".exe" if os.name == "nt" else ""
BIN = os.path.join(TOOLS, "r45", "devkitARM", "bin")
LIBRARIES = os.path.join(ROOT, "third_party")
SRC, ZLIB, TREMOR = os.path.join(ROOT, "src"), os.path.join(LIBRARIES, "zlib"), os.path.join(LIBRARIES, "tremor")

RELEASE_SHA1 = "31b40ceb272228dbd74b77d50a0e12cb0c308d11"      # edpJoyDs071.nds
TITLE = "edpJoyDS 0.7.1;edicpop@gmail.com;edicpop.blogspot.com"  # what the DS menu shows, as in the release

INCLUDES = ["-I" + os.path.join(LIBRARIES, name, "include") for name in ("libnds", "dswifi", "libfat")]
ARM9 = "-march=armv5te -mtune=arm946e-s -fomit-frame-pointer -ffast-math -mthumb -mthumb-interwork -DARM9 -w".split()
APP_FLAGS = ["-O3", *ARM9, "-fno-rtti", "-fno-exceptions"]
TREMOR_FLAGS = "-O2 -mthumb-interwork -D_ARM_ASSEM_ -fsigned-char".split()
# in the order of each library's own makefile: the linker takes them in that order
ZLIB_FILES = "adler32 compress crc32 deflate gzclose gzlib gzread gzwrite infback inffast inflate inftrees trees uncompr zutil".split()
TREMOR_FILES = "mdct dsp info misc floor1 floor0 vorbisfile res012 mapping0 codebook framing bitwise floor_lookup".split()


def tool(name):
    return os.path.join(BIN, name + EXE)


def run(*command):
    r = subprocess.run([str(c) for c in command], capture_output=True, text=True, cwd=ROOT)
    if r.returncode:
        raise SystemExit(f"failed: {' '.join(map(str, command))[:300]}\n{(r.stdout + r.stderr)[:3000]}")


def need(*paths):
    missing = [p for p in paths if not os.path.exists(p)]
    if missing:
        raise SystemExit("not found:\n  " + "\n  ".join(missing) + "\nSee README.md, \"Building\".")


def build():
    out = os.path.join(ROOT, "build")
    objects = lambda *p: os.path.join(out, *p)
    need(tool("arm-none-eabi-g++"), tool("grit"), tool("ndstool"))
    # the libraries of the release were built with older compilers than the program (docs/exact-match.md)
    r34, r26 = (os.path.join(TOOLS, r, "devkitARM", "bin", "arm-eabi-gcc" + EXE) for r in ("r34", "r26"))
    cc1 = os.path.join(TOOLS, "gcc442")
    need(r34, r26, os.path.join(cc1, "cc1" + EXE))
    tremor_compiler = [r26, "-B" + cc1.replace("\\", "/") + "/"]
    for d in ("zlib", "tremor", "gfx"):
        os.makedirs(objects(d), exist_ok=True)

    with ThreadPoolExecutor(4) as pool:
        gfx.convert(os.path.join(ROOT, "gfx"), objects("gfx"), tool("grit"), pool.map)
        jobs = [[tool("arm-none-eabi-g++"), *APP_FLAGS, *INCLUDES, "-I" + SRC, "-I" + out, "-I" + ZLIB, "-I" + TREMOR,
                 "-c", os.path.join(SRC, "main.cpp"), "-o", objects("main.o")],
                [r34, "-O3", *ARM9, *INCLUDES, "-I" + SRC, "-c", os.path.join(SRC, "nitrofs.c"), "-o", objects("nitrofs.o")]]
        jobs += [[r34, "-O3", "-mthumb-interwork", "-I" + ZLIB, "-c", os.path.join(ZLIB, f + ".c"), "-o", objects("zlib", f + ".o")] for f in ZLIB_FILES]
        jobs += [[*tremor_compiler, *TREMOR_FLAGS, "-I" + TREMOR, "-c", os.path.join(TREMOR, f + ".c"), "-o", objects("tremor", f + ".o")] for f in TREMOR_FILES]
        list(pool.map(lambda job: run(*job), jobs))

    for library, folder, files in (("libz.a", "zlib", ZLIB_FILES), ("libvorbisidec.a", "tremor", TREMOR_FILES)):
        if os.path.exists(objects(library)):
            os.remove(objects(library))
        run(tool("arm-none-eabi-ar"), "rcs", objects(library), *[objects(folder, f + ".o") for f in files])
    run(tool("arm-none-eabi-g++"), "-specs=ds_arm9.specs", "-mthumb", "-mthumb-interwork", "-Wl,-Map," + objects("edpJoyDS.map"),
        objects("main.o"), objects("nitrofs.o"), "-L" + out, *["-L" + os.path.join(LIBRARIES, name, "lib") for name in ("libnds", "dswifi", "libfat")],
        "-lfat", "-ldswifi9", "-lnds9", "-lz", "-lvorbisidec", "-o", objects("edpJoyDS.elf"))
    run(tool("arm-none-eabi-objcopy"), "-O", "binary", objects("edpJoyDS.elf"), objects("edpJoyDS.arm9"))

    os.makedirs(os.path.join(ROOT, "out"), exist_ok=True)
    nds = os.path.join(ROOT, "out", "edpJoyDS.nds")
    run(tool("ndstool"), "-c", nds, "-9", objects("edpJoyDS.arm9"), "-r9", "0x2000000", "-e9", "0x2000000", "-7", os.path.join(LIBRARIES, "default_arm7", "default.elf"), "-b", "gfx/banner.bmp", TITLE)
    sha1 = hashlib.sha1(open(nds, "rb").read()).hexdigest()
    same = sha1 == RELEASE_SHA1
    print(f"out/edpJoyDS.nds, {os.path.getsize(nds):,} bytes, SHA-1 {sha1}: {'identical to' if same else 'NOT identical to'} the released 0.7.1")
    return 0 if same else 1


if __name__ == "__main__":
    options = sys.argv[1:]
    if set(options) - {"--clean"}:
        raise SystemExit(__doc__)
    if "--clean" in options:
        for d in ("build", "out"):
            shutil.rmtree(os.path.join(ROOT, d), ignore_errors=True)
        sys.exit(0)
    sys.exit(build())
