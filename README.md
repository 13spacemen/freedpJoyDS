# freedpJoyDS

C++ source of **edpJoyDS 0.7.1**, a Nintendo DS homebrew program by edicpop, reconstructed from the released `.nds` file.

edpJoyDS makes a DS a wireless controller for a PC: joystick, mouse and keys. It is also a reader for text files, with an
English-Thai dictionary that can speak the words.

This is an unofficial reconstruction, not the author's own source.

## Branches

| Branch | Contents |
|---|---|
| **`master`** (this branch) | The source for further development. One compiler builds everything. The result is not the released file, and it will move away from it as the program changes. |
| [`bitperfect`](../../tree/bitperfect) | Kept as the reference. It builds the released file bit for bit (SHA-1 `31b40ceb272228dbd74b77d50a0e12cb0c308d11`), which takes four compilers. |

## What it does

- **Controller.** Sends the buttons, two sticks and the mouse over Wi-Fi to an edpJoy server, up to four of them. Keys
  stand for the sticks and move the mouse; its buttons are on the touch screen. Input can be recorded and played back.
- **Reader.** Opens text files in English or Thai (TIS-620), remembers where you were, and looks up the word you touch.
- **Dictionary.** Looks words up in the LEXiTRON English-Thai dictionary, keeps a history and plays recorded pronunciations.

The server that runs on the PC is a separate program by the same author and not part of this repository.
[docs/protocol.md](docs/protocol.md) describes how the DS talks to it, in enough detail to write one.

## Building

You need Windows and [Python](https://www.python.org/) 3. The libraries are in the repository; the compiler is not.

1. Clone this repository.
2. Download [`devkitARM_r45-win32.exe`](https://wii.leseratte10.de/devkitPro/devkitARM/r45%20%282015%29/) (18 MB). Its makers no longer offer this version; the link leads to an
   archive that keeps it.
3. In the repository's folder, unpack it into `toolchain`. It is a self-extracting archive, and Windows' own `tar` can open it:

       mkdir toolchain
       tar -xf %USERPROFILE%\Downloads\devkitARM_r45-win32.exe -C toolchain

4. Build. The result is `out\edpJoyDS.nds`.

       python build.py

The commands are for the Command Prompt. `python build.py --clean` removes `build/` and `out/`. To keep the compiler elsewhere, set the
environment variable `EDPJOY_TOOLCHAIN` to the folder that has `devkitARM` in it.

The SHA-256 of the download is `dac5d1c66eccacdba7c01817c3870cf9bd14396a6807689812ad1cec36039c11`. The build has not been tried on a DS yet.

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
| `docs/` | the network protocol |

## About the source

The names of functions and variables are ours; the texts on the screen are the author's.

Some code still looks odd. It was needed to reproduce the released file and is not needed here, so it can be simplified: code
marked `STAND-IN`, second names of functions that end in `_ool`, and hints such as `noinline`. The `bitperfect` branch explains
them in [docs/exact-match.md](../../blob/bitperfect/docs/exact-match.md).

## Credits and licence

- **edicpop** wrote edpJoyDS and drew its pictures. The program, pictures, fonts and texts are the author's work.
- **eris** wrote nitrofs.
- The libraries in `third_party/` have their own licences, each in its folder: **zlib** (in `zlib.h`), **Tremor** (`COPYING`), **libnds**,
  **dswifi**, **libfat** (in `fat.h`), and **default_arm7**, which contains maxmod.
- The word list the program uses is adapted from **LEXiTRON** by NECTEC.

No licence of the author's for edpJoyDS is known, so this repository has none for `src/` and `gfx/` and grants no rights to them.
