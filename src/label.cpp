#include "label.h"
#include <algorithm>
#include <string.h>
#include "dictionary.h"
#include "gfx.h"
#include "input.h"
#include "text.h"
#include "voice.h"

// false for Thai vowels and tone marks that are drawn above or below the letter before them
static bool isSpacing(u8 c)
{
  return !(c == 0xd1 || (c >= 0xd4 && c <= 0xda) || (c >= 0xe7 && c <= 0xee));
}

static bool isWordChar(u8 c)
{
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')
    || c == '-' || c == '.' || c == '\'' || c == '!';
}

Label::Label(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1)
{
  buf = newText(bufSize);
}

void Label::addScrollBar()
{
  scrollBar = new ScrollBar(this, tx1, ty0, ty1);
  scrollBar->total = textLen;
  tx1--;
  if (selection) selection->right = tx1;
}

void Label::addSelection()
{
  selection = new Selection(tx0, tx1, ty0, ty1);
}

void Label::setEditable()
{
  editable = true;
  if (selection) selection->yOff = yOff;
}

void Label::setColors(u16 fg, u16 bg)
{
  plainFg = fg;
  plainBg = bg;
}

void Label::show()
{
  visible = true;
  if (selection) selection->show();
  draw();
  if (scrollBar) {
    scrollBar->visible = true;
    scrollBar->draw();
    scrollBar->total = textLen;
    scrollBar->wake();
  }
}

void Label::hide()
{
  if (selection) selection->hide();
  if (scrollBar) {
    scrollBar->visible = false;
    scrollBar->total = textLen;
  }
  Widget::hide();
}

void Label::draw()
{
  if (!visible) return;
  eraseBox();
  drawText();
  drawBox();
  if (scrollBar) scrollBar->draw();
}

void Label::putText(const char *s)
{
  *buf = 0;
  appendText(buf, bufSize, s);
  caret = textLen = strlen(buf);
  textStart = 0;
  if (visible && scrollBar) {
    scrollBar->total = textLen;
    scrollBar->moveTo(0);
  }
  caretMoved();
}

void Label::print(const char *s)
{
  if (textLen + strlen(s) < bufSize) {
    strcat(buf, s);
    caret = textLen = strlen(buf);
  }
  if (visible && scrollBar) scrollBar->total = textLen;
}

void Label::addStyle(int from, int to, u16 fg, u16 bg, bool underline)
{
  styles.push_back({from, to, underline, fg, bg});
}

Style Label::styleAt(int p)
{
  for (const Style &style : styles)
    if (style.from <= p && p <= style.to) return style;
  return {0, 0, false, plainFg, plainBg};
}

// ---- drawing ----

void Label::nextCell(u8 c)
{
  cx++;
  if (cx > tx1 || c == '\n') {
    if (!wentBack) {
      lineLen[cy - ty0] = cx - tx0 + marks - backMarks;
      marks = 0;
      backMarks = 0;
    }
    cy++;
    cx = tx0;
  }
}

// back to the letter that a Thai mark belongs to
void Label::stepBack()
{
  if (cx == tx0 && cy > ty0) {
    cx = tx1;
    cy--;
    lineLen[cy - ty0]++;
    wentBack = true;
    backMarks++;
  }
  else {
    cx--;
    wentBack = false;
  }
}

void Label::drawText()
{
  int pos = textStart;
  cx = tx0;
  cy = ty0;
  caretX = caretY = 0xff;
  wentBack = false;
  for (int i = 0; i <= ty1 - ty0; i++) lineLen[i] = 0;
  if (caret == 0) {
    caretX = 0;
    caretY = ty0;
  }

  while (cy <= ty1 && buf[pos]) {
    if (pos == caret - 1) { caretX = cx + marks + 1 - tx0; caretY = cy; }
    else if (pos == caret) { caretX = cx + marks - tx0; caretY = cy; }
    u8 c = buf[pos++];
    if (c == 1) {            // \1\1 is the picture of a folder, \1\2 that of a file
      int picture = buf[pos++] == 1 ? 2 : 4;
      for (int i = 0; i < 2; i++) {
        glyph(cx, cy, picture + i, symbolsTiles, 0x3def, White);
        nextCell(c);
      }
    }
    else {
      if (!isSpacing(c)) {
        stepBack();
        marks++;
      }
      if (isLatin(c) || isThai(c)) {
        Style style = styleAt(pos - 1);
        putChar(cx, cy, c, style.fg, style.bg, style.underline, true);
      }
      nextCell(c);
    }
    if (buf[pos] == 0) {
      lineLen[cy - ty0] = cx + marks - tx0;
      marks = 0;
    }
  }
  shown = rowStart(cy < ty1 ? cy - ty0 + 1 : cy - ty0);
  more = buf[pos] != 0;
}

// ---- scrolling ----

static void copyRow(vu16 *to, const vu16 *from, int x0, int x1)
{
  for (int x = x0; x <= x1; x++) to[x] = from[x];
}

static void clearRow(vu16 *to, int x0, int x1)
{
  for (int x = x0; x <= x1; x++) to[x] = 0;
}

// Scrolls to the text from textStart on: up, or down as far as row `pageRow`.
void Label::scrollTo(bool up)
{
  canvas = backScreen;
  eraseBox();
  drawText();
  canvas = screen;

  const int x0 = tx0 * 8 + 1, x1 = tx1 * 8 + 6;
  const int y0 = ty0 * 16 + 1, y1 = ty1 * 16 + 14;
  const int height = y1 - y0;
  const int step = height > 29 ? height / 30 + 1 : 1;       // wait for the screen every `step` rows
  const int speed = height * (x1 - x0) / 0x3000 + 1;
  gesture = NoGesture;

  if (up) {
    for (int pos = y0; pos <= y1; ) {
      int bottom = y0 + y1 - pos;      // the new text begins here
      for (int y = y0; y <= bottom; y++) {
        if (y >= bottom - speed) clearRow(screen + y * 256, x0, x1);
        else copyRow(screen + y * 256, screen + (y + speed) * 256, x0, x1);
      }
      for (int y = y0; y <= pos; y++) copyRow(screen + (bottom + y - y0) * 256, backScreen + y * 256, x0, x1);
      pos += speed;
      if (pos % step == 0) swiWaitForVBlank();
    }
  }
  else {
    const int end = pageRow * 16;
    for (int pos = y0; pos <= end; ) {
      for (int y = y1; y >= pos; y--) {
        if (y <= pos + speed) clearRow(screen + y * 256, x0, x1);
        else copyRow(screen + y * 256, screen + (y - speed) * 256, x0, x1);
      }
      for (int y = y0 + end - pos, to = y0; y <= end; y++, to++)
        copyRow(screen + to * 256, backScreen + y * 256, x0, x1);
      pos += speed;
      if (pos % step == 0) swiWaitForVBlank();
    }
  }
  for (int y = y0; y <= y1; y++) copyRow(screen + y * 256, backScreen + y * 256, x0, x1);
  drawBox();
}

// Shows the text from textStart on, row by row from the bottom.
void Label::turnPageBack()
{
  canvas = backScreen;
  eraseBox();
  drawText();
  canvas = screen;

  const int y0 = ty0 * 16 + 1, y1 = ty1 * 16 + 14;
  const int height = y1 - y0;
  const int step = height > 59 ? height / 60 + 1 : 1;
  gesture = NoGesture;
  for (int y = y1; y >= y0; y--) {
    copyRow(screen + y * 256, backScreen + y * 256, tx0 * 8 + 1, tx1 * 8 + 6);
    if (y % step == 0) swiWaitForVBlank();
  }
  drawBox();
}

// Goes back about half a page from `start`, to a line break if there is one. Returns the place before the
// first character of that page.
int Label::findPageBefore(int start)
{
  const int middle = (ty0 + ty1) / 2;
  int pos = start, breakPos = 0;
  u8 row = ty1, breakRow = 0;
  u8 column = tx0;
  bool found = false, startsAtBreak = false;

  while (pos >= 0 && row >= middle) {
    u8 c = buf[pos];
    bool lineBreak = c == '\n' || pos == 0;
    if (lineBreak || column > tx1) {
      row--;
      column = tx0;
      if (lineBreak && pos == start) startsAtBreak = true;
      else if (lineBreak) {
        found = true;
        breakPos = pos;
        breakRow = row;
      }
    }
    else if (isLatin(c) || isThai(c)) column++;
    pos--;
  }
  if (found && pos >= 0) {
    pos = breakPos;
    row = breakRow;
  }
  pageRow = found && startsAtBreak ? (u8)(ty0 + ty1 - 1 - row) : -1;
  return pos;
}

void Label::showFrom(int p)
{
  textStart = p;
  eraseBox();
  drawText();
  drawBox();
  if (scrollBar) scrollBar->moveTo(textStart);
  caretMoved();
}

void Label::scrollOn()
{
  if (more) {
    textStart = std::min(textStart + shown, textLen);
    scrollTo(true);
  }
  if (scrollBar) {
    scrollBar->wake();
    scrollBar->moveTo(textStart);
  }
  caretMoved();
}

void Label::scrollBack()
{
  int before = findPageBefore(textStart - 1);
  textStart = before > 0 ? before + 1 : 0;
  if (pageRow >= 0) scrollTo(false);
  else turnPageBack();
  if (scrollBar) {
    scrollBar->wake();
    scrollBar->moveTo(textStart);
  }
  caretMoved();
}

// ---- editing ----

// Draws the text again and puts the selection under the caret.
void Label::caretMoved()
{
  if (!selection) return;
  draw();
  if (caretY == 0xff) {
    selection->clear();
    return;
  }
  selection->blinks = true;
  selection->erase();
  int x = editable ? tx0 + caretX : tileX;
  selection->select(x, x, caretY, caretY);
}

void Label::insertChar(u8 c)
{
  if (textLen < (int)bufSize) {
    memmove(buf + caret + 1, buf + caret, textLen - caret + 1);
    buf[caret] = c;
    caret++;
    textLen++;
  }
  caretMoved();
}

void Label::backspace()
{
  if (caret > 0) {
    caret--;
    memmove(buf + caret, buf + caret + 1, textLen - caret);
    textLen--;
  }
  caretMoved();
}

void Label::deleteChar()
{
  if (caret < textLen) {
    memmove(buf + caret, buf + caret + 1, textLen - caret);
    textLen--;
  }
  caretMoved();
}

// ---- the pen ----

int Label::rowStart(int row)
{
  int n = 0;
  for (int i = 0; i < row; i++) n += lineLen[i];
  return n;
}

// The character in a cell, counted from the first one on the screen, as if marks had cells too. -1: none.
int Label::cellAt(int row, int column)
{
  row -= ty0;
  column -= tx0;
  if (row < 0 || row > ty1 - ty0 || column < 0 || column >= lineLen[row]) return -1;
  return rowStart(row) + column;
}

// The place in the text of the character in a cell, -1: none.
int Label::charAt(int row, int column)
{
  int n = cellAt(row, column);
  if (n < 0) return -1;
  n += textStart;
  for (int i = textStart + rowStart(row - ty0); i <= n; i++)
    if (!isSpacing(buf[i])) n++;
  return n;
}

static void copyText(char *to, const char *from, int length, int size)
{
  length = std::min(length, size);
  memcpy(to, from, length);
  to[length] = 0;
}

// The word under the pen, and the caret goes there.
void Label::pickWord()
{
  *word = *word2 = *word3 = 0;
  int cell = cellAt(tileY, tileX);
  if (cell < 0) {
    caret = textLen;
    return;
  }
  caret = textStart + cell;

  const char *s = buf + charAt(tileY, tileX);
  if (*s & 0x80) {           // Thai has no spaces: the dictionary finds the end of the word
    copyText(word, s, strlen(s), 0x1f);
    return;
  }
  copyText(rest, s, strlen(s), 0x1f);

  const char *from = s;
  if (isWordChar(*s))
    while (from > buf && isWordChar(from[-1])) from--;
  for (char *copy : {word, word2, word3}) {
    const char *to = from;
    while (isWordChar(*to)) to++;
    copyText(copy, from, to - from, 0x1f);
    from = to;
    while (*from && !isWordChar(*from)) from++;
  }
}

void Label::copySelected()
{
  int x0 = pressX, x1 = dragX, y0 = pressY, y1 = dragY;
  if (y1 < y0 || (y1 == y0 && x1 < x0)) {
    std::swap(x0, x1);
    std::swap(y0, y1);
  }
  *selected = 0;
  int from = charAt(y0, x0), to = charAt(y1, x1);
  if (from < 0 || to < from) return;
  to++;
  while (!isSpacing(buf[to])) to++;    // with the marks of the last letter
  copyText(selected, buf + from, to - from, 0x200);
}

void Label::handlePen()
{
  if (scrollBar) scrollBar->handlePen();
  if (visible) {
    if (gesture == LongPressEnd) copyText(word, selected, strlen(selected), 0x20);
    if (penInside()) {
      if (gesture == Tap) {
        *selected = 0;
        pickWord();
        caretMoved();
      }
      else if (gesture == SwipeUp) scrollOn();
      else if (gesture == SwipeDown) scrollBack();
      else if (gesture == Hold && selection) {
        selection->select(dragX, pressX, dragY, pressY);
        copySelected();
      }
    }
  }
  if (selection) selection->blink();
}

// ---- reading aloud ----

void Label::readAloud(Label *title)
{
  const char *s = *selected ? selected : buf;
  gesture = NoGesture;

  int i = textStart;
  while (i <= textStart + shown && i < (int)strlen(s) && !screenTouched()) {
    if (dictionary->findSpokenWord(s + i, textStart + shown - i)) {
      char *word = dictionary->key;
      i += strlen(word);
      title->putText(word);
      title->draw();
      playWord(word);
      readGesture();
    }
    else i++;
  }
}
