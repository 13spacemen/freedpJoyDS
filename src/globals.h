// The program is one translation unit: main.cpp includes the rest,
// so globals are *defined* here, in the order of their addresses.
#pragma once
#include <nds.h>
// NO_BODY: the compiler writes no copy of its own of this helper and puts it in place at every call.
// ROM_BODY: the compiler keeps the body, also where it sees no call. Both are explained in docs/exact-match.md on the branch bitperfect.
#define ROM_BODY __attribute__((used))
#define NO_BODY __attribute__((gnu_inline))
bool soundFlag0;               // set/cleared around sound playback
bool soundFlag1;
touchPosition touch;           // touchRead's argument
struct Cursor {
    u16 x0, y0, w, h;          // set once by main: 0, 0, 0x100, 0x180
    u16 x, y;                  // last touch position in pixels
    char unusedBytes1[28];
};
Cursor cursor;
bool touchHeld;
short heldFrames;              // frames the stylus is down
bool longPress;                // held for 60 frames
static short gesture;          // 0 tap, 1 up, 2 down, 4 long press, 5 still held, 6 long press released; -1 consumed
// The settings, read and written as one block.
// The items of a StringList, as the settings keep them too: one per line, and where each begins.
struct StringStore {
  int starts[0x80];
  char text[0x400];
  int used;                  // always 0
  int count;
  void clear() { count = 0; used = 0; text[0] = 0; }
};
struct Settings {
    struct Place { char name[0x100]; int pos; } places[20];  // the texts read last and where
    StringStore words;         // the words looked up last (the dictionary page's list)
    StringStore phrases;       // the reader page's list
    char dir[0x81];            // the directory of the file list
    char file[0x100];          // the text that is open, "": none
    u8 dictMode;               // which dictionaries (Dictionary::mode)
    u8 unusedMode;             // only cleared
    char url0[0x20];           // server address of slot 0
    u8 rate;                   // 1..5, selects the repeat intervals
    u8 cpadOff;
    u8 cpadUse;                // 0 the stick, 1 with U D L R, 2 with the accelerometer
    u8 cpadUntouch;            // R1 lets the circle pad go
    bool cstickOff;
    u8 cstickUse;              // 0 the stick, 1 with Y X B A, 2 the gyroscope
    u8 cstickSpeed;            // 1..3
    u8 cstickRotate;           // 1: turned to the left
    u8 cpadAccel;              // 0 the stick, 1..3 the accelerometer's axes
    u8 mouse;                  // the mouse: 0 off, 1..3 speed, 7..9; 7 or 8 selects 'd' for stick 1 in mode 1
    u8 startKeys;              // 1: START/SELECT + U D L R type 1 2 .. - =
    u8 cpadKeys;               // 1: the circle pad types keys
    char url1[0x20], url2[0x20], url3[0x20];  // slots 1 to 3
};
Settings settings;
short tileRawY;                // the touch less the widget's offset, in pixels
short tileRawX;
short tileX;                   // the same in tiles of 8 pixels; -1 outside
short tileY;
bool keepText;
inline bool tileHit() { return tileX != -1 && tileY != -1; }
// Does the pen touch the screen? It ends the reading aloud. Two wordings of one test.
inline bool touched() { touchRead(&touch); return touch.px != 0 || touch.py != 0; }
inline bool touchedNow() { touchRead(&touch); if (touch.px != 0) return true; return touch.py != 0; }
bool playFlag[4];              // per-slot playback flags
bool blinkStick1;              // blink the activity label on stick-1 packets
bool blinkStick2;              // same for stick 2
struct StickPos { short x, y, kx, ky; };   // read from the stick; made from keys
StickPos cpadNow;
StickPos cpadSent;
StickPos cstickNow;
StickPos cstickSent;
StickPos mouseNow;
bool mouseMoved;
StickPos mouseSent;
// STAND-IN: the original has 8 bytes here that no code we know touches. They belong to
// this unit or to nothing: a variable whose only users the linker dropped, most likely. Name and type are ours.
u32 nobodyReads[2];
// STAND-IN: the original link read 6 input sections more than ours; their number orders ld's call stubs. That is what one
// more small object of newlib brings when the code names a function and ld then drops both. 245 functions fit; which one it was is not known. No code, no bytes.
__asm__(".global qsort");
