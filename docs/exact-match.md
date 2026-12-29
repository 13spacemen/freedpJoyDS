# The exact build

On this branch `python build.py` rebuilds the released edpJoyDS 0.7.1 bit for bit and fails if the SHA-1 is not
`31b40ceb272228dbd74b77d50a0e12cb0c308d11`.

## Compilers

The release was linked from parts that different compilers had built, as the ready-made libraries of that time were:

| Part | Compiler | Options |
|---|---|---|
| the program (`src/main.cpp`) | devkitARM r45, GCC 5.3.0 | `-O3`, Thumb |
| `src/nitrofs.c` | devkitARM r34, GCC 4.6 | `-O3`, Thumb |
| zlib 1.2.5 | devkitARM r34 | `-O3`, ARM |
| Tremor | GCC 4.4.2, as in devkitARM r27 | `-O2`, ARM |
| libnds, dswifi, libfat, the ARM7 program | used as released by devkitPro | |

No copy of devkitARM r27 could be found, so GCC 4.4.2 is built from GNU's source and used through r26's driver.

README.md says how to set them up.

## Odd places in the source

The program was compiled as one unit with `-O3`, so the compiler's guesses about the whole of it decide what each function looks
like. Where a natural wording gave other machine code than the release, the source helps the compiler along:

- **`STAND-IN`** marks code that does nothing for the program. The author wrote something there that steered the compiler, and what
  it was is not known. Most of them test `gone_`, a variable that nobody writes: the compiler removes the test, but only after it
  has changed its estimates.
- **Names that end in `_ool`** are second names of a function. They tell the compiler to call it and not to copy it in.
- **`noinline`, `noclone`, `always_inline`, `used`, `gnu_inline`** (also as `NO_BODY` and `ROM_BODY`) state decisions the
  compiler otherwise makes differently.
- **Some functions exist twice**, once as a method and once written out for a fixed argument. The compiler makes such copies itself.
- **`qsort` and `nobodyReads`** in `globals.h` are two traces of something the release was linked with. No code uses them.
- **Casts and tests that seem needless** are often there for the same reason.

A change to any of these usually keeps the program working and changes the file, so it belongs on `master`.
