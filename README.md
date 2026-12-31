# freedpJoyDS

C++ source of **edpJoyDS 0.7.1**, a Nintendo DS homebrew program by edicpop, reconstructed from the released `.nds` file.

edpJoyDS makes a DS a wireless controller for a PC: joystick, mouse and keys. It is also a reader for text files, with an
English-Thai dictionary that can speak the words.

This is an unofficial reconstruction, not the author's own source. This branch also fixes bugs of the released program; the commit messages list them.

## Branches

| Branch | Contents |
|---|---|
| **`master`** (this branch) | The source for further development. It builds with the current devkitPro tools. The result is not the released file, and it moves away from it as the program changes. |
| [`bitperfect`](../../tree/bitperfect) | Kept as the reference. It builds the released file bit for bit (SHA-1 `31b40ceb272228dbd74b77d50a0e12cb0c308d11`), which takes four compilers. |

## What it does

- **Controller.** Sends the buttons, two sticks and the mouse over Wi-Fi to an edpJoy server, up to four of them. Keys
  stand for the sticks and move the mouse; its buttons are on the touch screen. Input can be recorded and played back.
- **Reader.** Opens text files in English or Thai (TIS-620), remembers where you were, and looks up the word you touch.
- **Dictionary.** Looks words up in the LEXiTRON English-Thai dictionary, keeps a history and plays recorded pronunciations.

The server that runs on the PC is a separate program by the same author and not part of this repository.
[docs/protocol.md](docs/protocol.md) describes how the DS talks to it, in enough detail to write one.

## Building

You need [devkitPro](https://devkitpro.org/wiki/Getting_Started) with its Nintendo DS tools: choose "NDS Development" in the Windows installer, or
install the package group `nds-dev` with its `pacman`. Then, in the repository's folder:

    make

The result is `edpJoyDS.nds`. `make clean` removes what was built.

Tried with devkitARM r68 (GCC 16.1), libnds 2.0.2, calico 1.2.0, dswifi 2.1.0 and libfat 2.1.0. Tested in the emulator melonDS 1.1 with its
JIT recompiler switched off (with it, programs made with these tools stay blank there); not tried on a DS yet.

## Running

Copy `edpJoyDS.nds` to a flash card, or open it in an emulator that has an SD card. The program keeps its files in `/edicpop/` on the card:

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
| `src/main.cpp` | `main`: the screens' setup, the main loop, going to sleep |
| `src/main_screen.*` | the start page; it switches between the pages |
| `src/joypad_page.*`, `net.*`, `recorder.*` | the controller: input and packets, the connections, recording |
| `src/reader_page.*`, `file_browser.*`, `text_view.*` | the text reader, choosing a file, showing it |
| `src/dictionary_page.*`, `dictionary.*`, `voice.*` | the page of the dictionary, looking words up, speaking them |
| `src/widget.*`, `label.*`, `word_list.*`, `icon_bar.*`, `key_pad.*`, `ask_box.*`, `scroll_bar.*`, `selection.*` | what the pages are made of, one class per file |
| `src/input.*`, `settings.*`, `string_list.*`, `text.*` | the pen, the settings file, lists of words, helpers for strings |
| `src/nitrofs.*` | eris's file system driver, v0.8, for the sound files |
| `gfx/` | pictures and fonts as PNG; the build converts them with grit. To change one, edit the PNG. The program does not use what is in `gfx/unused/` |
| `third_party/` | zlib 1.2.5 and Tremor (low memory branch), as source |
| `Makefile` | the build |
| `docs/` | the network protocol |

## About the source

The names and the structure of the code are ours; the texts on the screen are the author's. For the code as the released program has it, see
[`bitperfect`](../../tree/bitperfect).

## Credits and licence

- **edicpop** wrote edpJoyDS and drew its pictures. The program, pictures, fonts and texts are the author's work.
- **eris** wrote nitrofs.
- The libraries in `third_party/` have their own licences: **zlib** (in `zlib.h`) and **Tremor** (`COPYING`).
- The word list the program uses is adapted from **LEXiTRON** by NECTEC.

No licence of the author's for edpJoyDS is known, so this repository has none for `src/` and `gfx/` and grants no rights to them.
