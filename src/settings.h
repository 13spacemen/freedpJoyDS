// The settings, kept in /edicpop/edicpop.ini.
#pragma once
#include <nds.h>
#include <sys/types.h>

// The items of a StringList: one per line, and where each begins.
struct StringStore {
  int starts[0x80];
  char text[0x400];
  int unused;
  int count;

  void clear() { count = 0; text[0] = 0; }
};

// The file is a copy of this struct, so its layout must not change.
struct Settings {
  struct Place { char name[0x100]; int pos; };
  Place places[20];          // where the user stopped in the texts read last; places[0].pos is the newest entry
  StringStore words;         // the history of the dictionary page
  StringStore phrases;       // the history of the reader page
  char dir[0x81];            // the directory in the file browser
  char file[0x100];          // the open text, "" if there is none
  u8 dictMode;               // Dictionary::mode
  u8 unused1;
  char url0[0x20];           // the address of server 1
  u8 rate;                   // 1..5: how often the input is sent again
  bool cpadOff;
  u8 cpadUse;                // 1: the cross is the circle pad
  u8 unused2;
  bool cstickOff;
  u8 cstickUse;              // 1: Y X B A are the c-stick
  u8 cstickSpeed;            // 1..3
  u8 cstickRotate;           // 1: turned to the left
  u8 unused3;
  u8 mouse;                  // 0: off, 1..3: Y X B A move the mouse at this speed
  u8 startKeys;              // 1: START or SELECT with the cross types 1 2 .. - =
  u8 cpadKeys;               // 1: the circle pad types keys
  char url1[0x20], url2[0x20], url3[0x20];

  char *url(int slot);       // the address of a server, slot 0..3
};
static_assert(sizeof(Settings) == 8816, "the settings file has this size");

extern Settings settings;

void loadSettings();
void saveSettings();

// Remembers the place in a text, and finds it again (0 if the text is not known).
void rememberPlace(const char *name, int pos);
int placeOf(const char *name);
