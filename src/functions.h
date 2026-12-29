#pragma once
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <fat.h>
#include <zlib.h>
#include "ivorbisfile.h"
#include "nitrofs.h"
#include <nds.h>
#include <dswifi9.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <dirent.h>
#include <netdb.h>

struct Canvas { u16 *px; };
Canvas bottomScreen[3];
Canvas topScreen;
u8 frames;
char *spokenWord;
struct Voice;
Voice *voice;
class Dictionary;
Dictionary *dictionary;
u8 typedKey;
u8 idleTicks;
Canvas topScreen1;
u16 powerControl;
bool finished;
u8 untouchedTicks;

class Dictionary; class ScreenPart; class Console; class Label; class TextView; class WordList; class Widget; class IconBar; class ScrollBar; class FileBrowser; class Selection; struct StringList;
class JoypadPage; class ReaderPage; class DictionaryPage; class MainScreen;
__attribute__((noinline)) void speechTimer();
inline void appendLog(char *, const char *);
__attribute__((noinline)) void appendLog_ool(char *, const char *);
__attribute__((noinline, noclone)) void drawCharOver(Console &, int, u8, short, const u16 *, u16, u16, bool);
__attribute__((noinline, noclone)) void drawChar(Console &, int, u8, short, const u16 *, u16, u16, bool);
void emptyA();
void emptyB();
__attribute__((noinline)) void readGesture();
bool penDown();
void waitFrame();
void emptyC();
 void drawLabel(Label *) __asm__("drawLabel");
__attribute__((always_inline)) inline void hideTextView(Label *);
void hideTextView_ool(Label *);
void emptyD();
void countFrame();
uint anyInput();
inline void appendText(char *, uint, const char *);
inline void appendText_ool(char *, uint, const char *);
__attribute__((noinline)) inline void saveSettings();
__attribute__((noinline)) inline bool locatePen(ScreenPart &, int);
inline void playWord(Voice *, char *);
__attribute__((noinline)) inline void setLabelVisible(Label *, bool);
inline void splitPath(FileBrowser *);
__attribute__((noinline)) inline void splitPath_ool(FileBrowser *);
