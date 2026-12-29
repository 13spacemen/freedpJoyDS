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


// Order of the classes: Widget, those of controls.h, JoypadPage (joypad.h), those of main_screen.h. The compiler writes their
// tables of virtual methods in that order.

// What is drawn into a part of the screen: a widget, or the selection in a label.
class ScreenPart {
public:
    bool hasText = false, unusedFlag;
    Canvas *canvas = 0;        // what is drawn on: one of the bottom screen's three, or the top screen
    u16 *px = 0, *back = 0, *third = 0;  // the bottom screen's pictures: the one shown, the one a scroll brings in
    u32 unusedWord;
    u16 fill = 0;              // the colour of the rows that come free in a scroll
    int y = 0, x = 0, src = 0, dst = 0;  // the scrolling loops count in these
    u8 firstRow = 0;           // 10 on the top screen
    bool hasFirstRow = false;  // set on the top screen
    bool anim = false;         // a scroll moves row by row
    s16 penX = 0, penY = 0, pressX = 0, pressY = 0;
    bool enabled = false;
    u8 xOff = 0, yOff = 0;     // the text's origin in pixels
    bool onTop = false;        // on the top screen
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
    u16 pixelColor = 0;        // colour of the last pixel
    int lastPixel = 0;         // its index
    u8 cw = 0, ch = 0;         // character size
    u8 upper[8][8] = {}, lower[8][8] = {};  // the character unpacked, [column][row]
    Console() { cw = 8; ch = 16; }
    inline void glyph(int cx, u8 cy, short c, const u16 *font, u16 fg, u16 bg, bool under, bool over = false);
    inline void useTop(Canvas *screen = &topScreen);
    inline void useBottom(Canvas *screen = bottomScreen);  // the canvas is left to the caller
};

struct TextRange { u8 x0, x1, y0, y1; } __attribute__((aligned(4)));
// The selected text of a label.
class Selection : public ScreenPart {
public:
    u16 row = 0, column = 0;
    u8 left = 0, right = 0, top = 0, bottom = 0;  // the text: columns and rows
    union {                    // the selection: columns and rows
      struct { u8 x0, x1, y0, y1; };
      TextRange range;
    };
    u8 visible = 0;            // a u8
    bool blinks = false;
    u16 color = 0;
    uint last = 0;             // index of the last pixel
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
    inline void erase();
    void unmark(char on);
    inline void mark(u8 a, u8 b, u8 c, u8 d);
    void underlineAll(u16 c);
    void markRows(int x0, int x1, int y0, int y1, char on);
};

// What is on the screen: a rectangle of cells, its frame, and text in it.
class Widget : public Console {
public:
    Widget(u8 x0, u8 x1, u8 y0, u8 y1);
    virtual void scrollBack() {}
    virtual void scrollOn() {}
    virtual void showFrom(int) {}
    virtual void goHome() {}
    virtual void openPage(u8) {}
    void drawLine(int x1, int y1, int x2, int y2, int color);
    void advanceCell(int c);
    void eraseBox();
    void append(const char *s);
    void drawText();
    void drawBox();
    inline void scrollTextUp();
    void scrollTextDown();
    char *copyCells(u8 x0, u8 x1, u8 y0, u8 y1);
    void pickWord(u8 y, u8 x, int one);
    const u16 *font = 0;           // the glyphs of the character drawn last
    u16 bufSize = 0;           // room in the text buffer
    short *lineLen = 0;        // characters in each line on the screen
    char *oldBuf = 0;          // the text before a character was inserted
    u8 marks = 0, backMarks = 0;  // Thai marks in the line so far; those drawn at the end of the line before
    bool visible = false;
    bool wentBack = false;     // the last mark went to the end of the line before
    bool trans = false;        // lines are mixed with what is there
    bool more = false;         // there is text after what fits
    char *buf = 0;             // the text buffer setText and append fill
    bool styled = false;
    bool fromOrigin = false;   // the pen is measured from the text's origin (locatePen)
    u8 tx0 = 0, ty0 = 0, tx1 = 0, ty1 = 0;  // the rectangle in tiles, inclusive
    u8 cx = 0, cy = 0;         // the cell the next character goes to
    u8 bx0 = 0, by0 = 0, bx1 = 0, by1 = 0;  // the box drawn, in tiles
    u8 caretX = 0, caretY = 0;  // the caret's cell, 0xFF: not on the screen
    u8 textRow = 0;            // the row the text ends in after a scroll back
    u16 color = 0;
    u16 frameColor = 0;
    char *textCopy = 0;        // the text is copied here when a long press ends
    char *copy1 = 0, *copy2 = 0;  // two more, copied with it
    char *text = 0;
    char *stem = 0;            // the word tried if the selection is not found
    char *line = 0;            // another selection: goes before the copy
    char *picked = 0;          // the word touched, "": none
    int pos = 0;               // the character being drawn
    int textStart = 0;         // the first character on the screen
    int textLen = 0;           // its length, set by append
    int textEnd = 0;
    short nextLine = 0;        // characters in the first line: where a scroll down starts
    short shown = 0;           // how many characters fit on the screen
    char unusedBytes1[2];
    bool hasNextLine = false, hasLineBefore = false;
    bool foundBreak = false, atBreak = false;  // scroll back: a line break was passed; the text started right after one
    char unusedBytes2[6];
    int styleFrom = 0, styleTo = 0;  // the characters the style in use covers
    bool underline = false;
    u16 fg = 0, bg = 0;        // text colours
    char unusedBytes3[14];
    bool plainUnderline = false;  // the style outside the list's ranges
    u16 plainFg = 0, plainBg = 0;  // its colours
    Style next = {};                // the style that addStyle puts in the list
    StyleList *styles = 0;
    Style *style = 0;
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
    inline void drawCaret();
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
