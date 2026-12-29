// The base of everything on the screen.
#pragma once
#include <nds.h>
#include <stdio.h>
#include <vector>
#include "globals.h"

// pictures, 32x32 in 15-bit colour
typedef std::vector<u16 *> Frames;
// a style: the characters from..to of a text, their underline and colours
struct Style { short unused; int from, to; bool underline; short fg, bg; };
typedef std::vector<Style> StyleList;
// The same list for a walk through it: begin() and end() read the pointers anew each time.
struct StyleWalk {
  Style *first, *last;
  static Style *it(Style *const &p) { return p; }
  Style *begin() { return it(first); }
  Style *end() { return it(last); }
};

// a function that is called, never copied in
#define NOINLINE __attribute__((noinline))

// Order of the classes: Widget, those of controls.h, JoypadPage (joypad.h), those of main_screen.h. The compiler writes their
// tables of virtual methods in that order.

// What is drawn into a part of the screen: a widget, or the selection in a label.
class ScreenPart {
public:
    bool hasText, unusedFlag;
    Canvas *canvas;            // what is drawn on: one of the bottom screen's three, or the top screen
    u16 *px, *back, *third;    // the bottom screen's pictures: the one shown, the one a scroll brings in
    u32 unusedWord;
    u16 fill;                  // the colour of the rows that come free in a scroll
    int y, x, src, dst;        // the scrolling loops count in these
    u8 firstRow;               // 10 on the top screen
    bool hasFirstRow;          // set on the top screen
    bool anim;                 // a scroll moves row by row
    s16 penX, penY, pressX, pressY;
    bool enabled;
    u8 xOff, yOff;             // the text's origin in pixels
    bool onTop;                // on the top screen
    ScreenPart()
    {
      px = bottomScreen[0].px;
      back = bottomScreen[1].px;
      third = bottomScreen[2].px;
      firstRow = 0;
      hasFirstRow = false;
      anim = true;
      fill = 0;
      enabled = true;
      hasText = true;
      unusedFlag = false;
      onTop = false;
      canvas = bottomScreen;
      penX = penY = pressX = pressY = -1;
      xOff = 0;
      yOff = 0;
    }
};

// Draws characters. A font character is 16 halfwords: 8 columns of a top and a bottom half.
class Console : public ScreenPart {
public:
    u16 pixelColor;            // colour of the last pixel
    int lastPixel;             // its index
    u8 cw, ch;                 // character size
    u8 upper[8][8], lower[8][8];  // the character unpacked, [column][row]
    Console() { cw = 8; ch = 16; }
    inline void glyph(int cx, u8 cy, short c, const u16 *font, u16 fg, u16 bg, bool under);  // glyph.inl
    inline void glyphOver(int cx, u8 cy, short c, const u16 *font, u16 fg, u16 bg, bool under);  // glyph.inl
    inline void useTop(Canvas *screen = &topScreen);
    inline void useBottom(Canvas *screen = bottomScreen);  // the canvas is left to the caller
};

// the bottom screen as the selection's code writes it: signed
struct Screen { s16 *px; };
struct TextRange { u8 x0, x1, y0, y1; } __attribute__((aligned(4)));
// The selected text of a label.
class Selection : public ScreenPart {
public:
    u16 row, column;
    u8 left, right, top, bottom;  // the text: columns and rows
    union {                    // the selection: columns and rows
      struct { u8 x0, x1, y0, y1; };
      TextRange range;
    };
    u8 visible;                // a u8
    bool blinks;
    u16 color;
    uint last;                 // index of the last pixel
    Selection(u8 left, u8 right, u8 top, u8 bottom)
    {
      row = top; column = left; x0 = x1 = left; y0 = y1 = top; blinks = true; canvas = &bottomScreen[1];
      this->left = left; this->right = right; this->top = top; this->bottom = bottom; color = 0x240;
    }
    inline void underline(int cx0, int cx1, int cy0, int cy1, u16 c);
    inline void hide();
    inline void blink();
    inline void rect(int cx0, int cx1, int cy0, int cy1, u16 c, bool a, bool b);
    inline void fill(u16 c, bool a, bool b);
    inline void unmarkEachRow(char on);
    inline void fillCells(int cx0, int cx1, int cy0, int cy1, u16 c, bool a, bool b);
    inline void fillSelection(u16 c, bool a, bool b);
    inline void show(bool v);
    inline void setRange(const TextRange &n);
    inline void setSelection(u8 a, u8 b, u8 c, u8 d);
    __attribute__((always_inline)) inline void erase();
    inline void eraseLate();
    __attribute__((noinline, noclone)) void unmark(char on);
    __attribute__((noinline)) inline void mark(u8 a, u8 b, u8 c, u8 d);
    void underlineAll(u16 c);
    void markRows(int x0, int x1, int y0, int y1, char on) __asm__("markRows");
    void markRows_ool(int x0, int x1, int y0, int y1, char on) __asm__("markRows");
};

// What is on the screen: a rectangle of cells, its frame, and text in it.
class Widget : public Console {
public:
    NOINLINE Widget(u8 x0, u8 x1, u8 y0, u8 y1);
    virtual void scrollBack() {}
    virtual void scrollOn() {}
    virtual void showFrom(int) {}
    virtual void goHome() {}
    virtual void openPage(u8) {}
    __attribute__((noinline)) void drawLine(int x1, int y1, int x2, int y2, int color);
    __attribute__((noinline)) void advanceCell(int c);
    __attribute__((noinline)) void eraseBox();
    __attribute__((noinline)) void append(const char *s);
    __attribute__((noinline)) void drawText();
    __attribute__((noinline)) void drawBox();
    __attribute__((noinline)) inline void scrollTextUp();
    __attribute__((noinline)) void scrollTextDown();
    char *copyCells(u8 x0, u8 x1, u8 y0, u8 y1);
    __attribute__((noinline)) void pickWord(u8 y, u8 x, int one);
    const u16 *font;           // the glyphs of the character drawn last
    u16 bufSize;               // room in the text buffer
    short *lineLen;            // characters in each line on the screen
    char *oldBuf;              // the text before a character was inserted
    u8 marks, backMarks;       // Thai marks in the line so far; those drawn at the end of the line before
    bool visible;
    bool wentBack;             // the last mark went to the end of the line before
    bool trans;                // lines are mixed with what is there
    bool more;                 // there is text after what fits
    char *buf;                 // the text buffer setText and append fill
    bool styled;
    bool fromOrigin;           // the pen is measured from the text's origin (locatePen)
    u8 tx0, ty0, tx1, ty1;     // the rectangle in tiles, inclusive
    u8 cx, cy;                 // the cell the next character goes to
    u8 bx0, by0, bx1, by1;     // the box drawn, in tiles
    u8 caretX, caretY;         // the caret's cell, 0xFF: not on the screen
    u8 textRow;                // the row the text ends in after a scroll back
    u16 color;
    u16 frameColor;
    char *textCopy;            // the text is copied here when a long press ends
    char *copy1, *copy2;       // two more, copied with it
    char *text;
    char *stem;                // the word tried if the selection is not found
    char *line;                // another selection: goes before the copy
    char *picked;              // the word touched, "": none
    int pos;                   // the character being drawn
    int textStart;             // the first character on the screen
    int textLen;               // its length, set by append
    int textEnd;
    short nextLine;            // characters in the first line: where a scroll down starts
    short shown;               // how many characters fit on the screen
    char unusedBytes1[2];
    bool hasNextLine, hasLineBefore;
    bool foundBreak, atBreak;  // scroll back: a line break was passed; the text started right after one
    char unusedBytes2[6];
    int styleFrom, styleTo;    // the characters the style in use covers
    bool underline;
    u16 fg, bg;                // text colours
    char unusedBytes3[14];
    bool plainUnderline;       // the style outside the list's ranges
    u16 plainFg, plainBg;      // its colours
    Style next;                // the style that addStyle puts in the list
    StyleList *styles;
    Style *style;
    bool isVisible() { return visible; }
    void addStyle(int from, int to, u16 fg, u16 bg, bool under)
    {
      next.unused = 0;
      next.from = from;
      next.to = to;
      next.fg = fg;
      next.bg = bg;
      next.underline = under;
      styles->insert(styles->end(), next);
    }
    inline void putChar(u8 cx, u8 cy, u8 c, u16 fg, u16 bg, bool under);
    inline void walkBack(char *s, int start);
    inline void copyRows(u16 *to, u16 *from, short j, int x0, int y0, int x1, int y1);
    inline void upBy(u16 *to, u8 s, short bottom, int x0, int y0, int x1);
    inline void downBy(u16 *to, u8 s, const int &pos, int x0, int x1, int y1);
    inline void scroll(bool up);
    inline void scrollStandIn(bool up);  // the same with stand-ins (scroll.inl)
    inline void advance(int c);  // advanceCell's text
    inline void styleAt(int p);
    inline void putCharOver(u8 cx, u8 cy, u8 c, u16 fg, u16 bg, bool under);
    static inline bool spacing(u8 c);  // false: a Thai vowel or tone mark, drawn over the letter before it
    inline short charAt(u8 y, u8 x);  // the character in a cell, -1: none
    inline void copyText(short from, short to);
    inline void hide();
    // a line down and a line across
    inline void vline(int x, int y0, int y1, int color);
    inline void hline(int y, int x0, int x1, int color);
    inline void caretGlyph(u8 x, u8 y, uint ch);
    inline void pageCopy(u16 x0, int y0, u16 x1, int y1);
    inline void pageRows(u16 x0, u16 y0, u16 x1, u16 y1);
    inline void pageBack(u16 x0, u16 y0, u16 x1, u16 y1);
    inline void stepBackMark();
    __attribute__((noinline)) inline void drawCaret();
};

// A filled rectangle, corners inclusive (`mix` ors the
// colour into what is there).
static void fillRect(Widget *w, bool *mix, short x0, short x1, short y0, short y1, int color)
{
  for (int x = x0; x <= x1; x++)
    for (int y = y0; y <= y1; y++)
      if (!*mix) w->canvas->px[y * 256 + x] = color | 0x8000;
      else w->canvas->px[y * 256 + x] |= color | 0x8000;
}
inline void Widget::hide() { visible = false; eraseBox(); }
