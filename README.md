# freedpJoyDS

C++ source of **edpJoyDS 0.7.1**, a Nintendo DS homebrew program by edicpop, reconstructed from the released `.nds` file.

edpJoyDS makes a DS a wireless controller for a PC: joystick, mouse and keys. It is also a reader for text files, with an
English-Thai dictionary that can speak the words.

This is an unofficial reconstruction, not the author's own source.

## Branches

| Branch | Contents |
|---|---|
| [`master`](../../tree/master) | The source for further development. One compiler builds everything. The result is not the released file, and it will move away from it as the program changes. |
| **`bitperfect`** (this branch) | Kept as the reference. It builds the released file bit for bit (SHA-1 `31b40ceb272228dbd74b77d50a0e12cb0c308d11`), which takes four compilers. |

Only changes that keep that SHA-1 belong on this branch, such as documentation or a clearer wording of the same code.

## What it does

- **Controller.** Sends the buttons, two sticks and the mouse over Wi-Fi to an edpJoy server, up to four of them. Keys
  stand for the sticks and move the mouse; its buttons are on the touch screen. Input can be recorded and played back.
- **Reader.** Opens text files in English or Thai (TIS-620), remembers where you were, and looks up the word you touch.
- **Dictionary.** Looks words up in the LEXiTRON English-Thai dictionary, keeps a history and plays recorded pronunciations.

The server that runs on the PC is a separate program by the same author and not part of this repository.
[docs/protocol.md](docs/protocol.md) describes how the DS talks to it, in enough detail to write one.

## Building

You need Windows and [Python](https://www.python.org/) 3, and [Git](https://git-scm.com/) with Git Bash. The libraries are in the repository; the four
compilers of the release are not ([docs/exact-match.md](docs/exact-match.md) says why it takes four). If you only want to build the
program, the branch `master` needs one.

1. Clone this repository and check out this branch: `git checkout bitperfect`.
2. Download these files. The makers of devkitARM no longer offer these versions; the links lead to an archive that keeps them.

   | File | What it is | SHA-256 |
   |---|---|---|
   | [`devkitARM_r45-win32.exe`](https://wii.leseratte10.de/devkitPro/devkitARM/r45%20%282015%29/) | the compiler of the program | `dac5d1c66eccacdba7c01817c3870cf9bd14396a6807689812ad1cec36039c11` |
   | [`devkitARM_r34-win32.exe`](https://wii.leseratte10.de/devkitPro/devkitARM/r34%20%282011%29/) | the compiler of zlib and nitrofs | `1fcd59d869081f3253fbbd77c25bffccd82f7e1a740fee0da62d03583b013276` |
   | [`devkitARM_r26-win32.exe`](https://wii.leseratte10.de/devkitPro/devkitARM/r26%20%282009%29/) | headers and driver for Tremor's compiler | `122ccf4091f506b77158f0695d20f85e4dc1505853b3f6dee1942f9c291785fa` |
   | [`gcc-core-4.4.2.tar.bz2`](https://ftp.gnu.org/gnu/gcc/gcc-4.4.2/) | Tremor's compiler, as source | `d5f354fb02663ec3f07d31588f072b9418e9ed798e173d17b90ae295d6d88f0d` |
   | [`gmp-4.3.2.tar.bz2`](https://ftp.gnu.org/gnu/gmp/) | needed to build it | `936162c0312886c21581002b79932829aa048cfaf9937c6265aeaa14f1cd1775` |
   | [`mpfr-2.4.2.tar.bz2`](https://ftp.gnu.org/gnu/mpfr/) | needed to build it | `c7e75a08a8d49d2082e4caee1591a05d11b9d5627514e678f02d66a124bcf2ba` |
   | [`w64devkit-x86-2.12.1.7z.exe`](https://github.com/skeeto/w64devkit/releases/tag/v2.12.1) | the Windows compiler that builds it | `58deaaa79fea67fea6ee87e3af4bd10bf82d185980acb9ec2477d3bb3a81df9e` |

3. In the repository's folder, unpack the four `.exe` files into `toolchain`. They are self-extracting archives, and Windows' own `tar`
   can open them. In the Command Prompt:

       mkdir toolchain\r45 toolchain\r34 toolchain\r26
       tar -xf %USERPROFILE%\Downloads\devkitARM_r45-win32.exe -C toolchain\r45
       tar -xf %USERPROFILE%\Downloads\devkitARM_r34-win32.exe -C toolchain\r34
       tar -xf %USERPROFILE%\Downloads\devkitARM_r26-win32.exe -C toolchain\r26
       tar -xf %USERPROFILE%\Downloads\w64devkit-x86-2.12.1.7z.exe -C toolchain

4. Build GCC 4.4.2 in Git Bash. This is needed once and takes about 15 minutes or more.

       sh scripts/build_gcc442.sh ~/Downloads

5. Build. The result is `out\edpJoyDS.nds`; the build fails if it is not the released file.

       python build.py

`python build.py --clean` removes `build/` and `out/`. To keep the compilers elsewhere, set the environment variable `EDPJOY_TOOLCHAIN`
to the folder that stands for `toolchain`.

## Running

Copy `edpJoyDS.nds` to a flash card. The program keeps its files in `/edicpop/` on the card:

| File | What for |
|---|---|
| `edicpop.ini` | the settings; the program writes it |
| `lexitron-et-2.0.idx`, `lexitron-et-2.0.dict` | the dictionary, in StarDict format |
| `sound/LexEnglishOGG_*`, `sound/LexThaiOGG_*` | the spoken words |
| `record1.dat`, `record2.dat` | recorded input |

The dictionary and the sounds are not included here. The author's site is <https://edicpop.blogspot.com>.

## Layout

| Path | Contents |
|---|---|
| `src/main.cpp` | `main` and what happens in a frame; it includes the rest, as the program is one translation unit |
| `src/main_screen.*`, `pages.inl`, `pages_input.inl` | the start page, how the pages are built, what a tap does |
| `src/joypad.*`, `network.*`, `recorder.h` | the controller: input, packets, recording |
| `src/reader.inl`, `text_view.inl` | the text reader and its file browser |
| `src/dictionary.*`, `translate.inl`, `string_list.h`, `speech.inl` | looking up words, their history, speaking them |
| `src/widget.*`, `controls.h`, `label.inl`, `icon_bar.inl`, `keyboard.inl` | what the pages are made of |
| `src/drawing.inl`, `glyph.inl`, `scroll.inl`, `widget_scroll.inl`, `label_show.inl`, `touch.inl` | drawing, scrolling, the pen |
| `src/nitrofs.*` | eris's file system driver, v0.8 |
| `gfx/` | pictures and fonts as PNG; the build converts them. To change one, edit the PNG. `gfx/unused/` is in the program but never shown |
| `third_party/` | the libraries: zlib 1.2.5 and Tremor (low memory branch) as source; libnds 1.5.10, dswifi 0.3.17, libfat 1.0.14 and default_arm7 0.5.27 as devkitPro released them, without the parts that are not needed |
| `build.py`, `scripts/` | the build |
| `docs/` | the network protocol; the exact build and the odd places in the source |

## About the source

The names of functions and variables are ours; the texts on the screen are the author's.

Some code looks odd because the compiler has to make the same decisions as it did for the release. Such places are marked
`STAND-IN`, and [docs/exact-match.md](docs/exact-match.md) explains them. Leave them as they are on this branch.

## Credits and licence

- **edicpop** wrote edpJoyDS and drew its pictures. The program, pictures, fonts and texts are the author's work.
- **eris** wrote nitrofs.
- The libraries in `third_party/` have their own licences, each in its folder: **zlib** (in `zlib.h`), **Tremor** (`COPYING`), **libnds**,
  **dswifi**, **libfat** (in `fat.h`), and **default_arm7**, which contains maxmod.
- The word list the program uses is adapted from **LEXiTRON** by NECTEC.

No licence of the author's for edpJoyDS is known, so this repository has none for `src/` and `gfx/` and grants no rights to them.
