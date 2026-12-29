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
void speechTimer();
inline void appendLog(char *, const char *);
void drawCharOver(Console &, int, u8, short, const u16 *, u16, u16, bool);
void drawChar(Console &, int, u8, short, const u16 *, u16, u16, bool);
void emptyA();
void emptyB();
void readGesture();
bool penDown();
void waitFrame();
void emptyC();
 void drawLabel(Label *);
inline void hideTextView(Label *);
void emptyD();
void countFrame();
uint anyInput();
inline void appendText(char *, uint, const char *);
// an empty text with room for n characters and the 0 behind them
inline char *newText(uint n) { return new char[n + 1](); }
inline void saveSettings();
inline bool locatePen(ScreenPart &, int);
inline void playWord(Voice *, char *);
inline void setLabelVisible(Label *, bool);
inline void splitPath(FileBrowser *);
