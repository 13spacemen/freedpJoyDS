

// draws the caret
inline void Widget::caretGlyph(u8 x, u8 y, uint ch)
{
  u16 fg = this->fg;
  bool under = underline;
  font = latinFont;
  drawCharOver(*this, x, y, ch, font, fg, 0x14A5, under);
}
inline void Widget::drawCaret()
{
  eraseBox();
  drawText();
  drawBox();
  drawLine((bx1 - 5) * 8, by1 * 16, (bx1 - 5) * 8 + 0x2f, by1 * 16, 0);
  drawLine((bx1 - 10) * 8, by1 * 16, (bx1 - 10) * 8 + 0x1f, by1 * 16, 0);
  drawLine((bx1 - 10) * 8, by1 * 16, (bx1 - 10) * 8, by1 * 16 + 15, 0);
  drawLine((bx1 - 6) * 8, by1 * 16, (bx1 - 6) * 8, by1 * 16 + 15, 0);
  drawLine((bx1 - 5) * 8, by1 * 16, (bx1 - 5) * 8, by1 * 16 + 15, 0);
  caretGlyph(bx1 - 10, by1, 1);
  caretGlyph(bx1 - 9, by1, 0x540);
  caretGlyph(bx1 - 8, by1, 0x4FC);
  caretGlyph(bx1 - 7, by1, 1);
  caretGlyph(bx1 - 5, by1, 0x474);
  caretGlyph(bx1 - 4, by1, 0x452);
  caretGlyph(bx1 - 3, by1, 0x52F);
  caretGlyph(bx1 - 2, by1, 0x474);
  caretGlyph(bx1 - 1, by1, 0x496);
  caretGlyph(bx1, by1, 0x50D);
}

inline void ScrollBar::setPos(int p)
{
  pos = p;
  if (pos < 0) pos = 0;
  else if (pos > total) pos = total;
}
// the pen on the scroll bar
inline void ScrollBar::dragScrollBar()
{

  if (isVisible() && !isHeld()) {
    locatePen(*this, fromOrigin);
    if (tileHit() && tileX >= tx0 && tileX <= tx1 && tileY >= ty0 && tileY <= ty1) if (gesture == 0) {
      held = false;
      heldFrames = 0;
      if (tileY == ty0) target->scrollBack();
      else if (tileY == ty1) target->scrollOn();
      else if (tileY > ty0 && tileY < ty1) {
        int y = tileRawY, b = ty1 * 16 - 5;
        if (y > b) setPos(total);
        else setPos(total > 0 ? (float)(y - ((ty0 + 1) * 16 + 3)) / (b - ((ty0 + 1) * 16 + 3)) * total : 0);
        target->showFrom(pos);
      }
    }
    if (canHold) if (!isHeld()) {
      if (frames == 120) heldFrames++;
      if (heldFrames > 2) {
        held = true;
        bool mix = false;
        short x0 = tx0 * 8, x1 = tx0 * 8 + 6, y0 = ty0 * 16 + 1, y1 = ty1 * 16 + 14;
        fillRect(this, &mix, x0, x1, y0, y1, 0x7fff);
      }
    }
  }
}

// draws the scroll bar
inline void ScrollBar::draw()
{
  if (isVisible() && !isHeld()) {
    eraseBox();
    if (total > 0) thumb = (ty1 * 16 - 5 - ((ty0 + 1) * 16 + 3)) * ((float)pos / total) + ((ty0 + 1) * 16 + 3);
    else thumb = 0;
    if (thumb < (ty0 + 1) * 16 + 3) thumb = (ty0 + 1) * 16 + 3;
    bool mix = false;
    short x0 = tx0 * 8 + 2, x1 = tx0 * 8 + 5, y0 = thumb - 1, y1 = thumb + 2;
    fillRect(this, &mix, x0, x1, y0, y1, 0);
    drawChar(*this, tx0, ty0, 0x12, symbolsFont, 0x3def, 0x7fff, false);
    drawChar(*this, tx0, ty1, 1, symbolsFont, 0x3def, 0x7fff, false);
    drawColumn(this, tx0 * 8, ty0 * 16 + 1, ty1 * 16 + 14, frameColor);
    drawColumn(this, tx0 * 8 + 7, ty0 * 16 + 1, ty1 * 16 + 14, frameColor);
    drawRow(this, ty0 * 16, tx0 * 8 + 1, tx0 * 8 + 6, frameColor);
    drawRow(this, ty0 * 16 + 15, tx0 * 8 + 2, tx0 * 8 + 5, frameColor);
    drawRow(this, ty1 * 16, tx0 * 8 + 2, tx0 * 8 + 5, frameColor);
    drawRow(this, ty1 * 16 + 15, tx0 * 8 + 1, tx0 * 8 + 6, frameColor);
  }
}

#define F5(x) x x x x x
static inline void markNamesStandIn() { unsigned q = gesture, t = q; F5(F5(t = q >> t; t = q << t;) F5(t = q >> t; t = q << t;) t = q >> t; t = q << t;) if (__builtin_constant_p(q)) asm volatile("" :: "r"(t)); }
#undef F5
inline void Selection::fillCells(int cx0, int cx1, int cy0, int cy1, u16 c, bool a, bool b)
{
  cy0 += yOff;
  cy1 += yOff;
  for (int x = cx0; x < cx1; x++)
    for (int y = cy0; y <= cy1; y++) {
      uint i = y * 256 + x;
      if (a) canvas->px[i] |= ((Screen *)bottomScreen)->px[i]; else canvas->px[i] = c;
      if (b) ((Screen *)bottomScreen)->px[i] = c | 0x8000; else ((Screen *)bottomScreen)->px[i] |= c | 0x8000;
      last = i;
    }
}
inline void Selection::fillSelection(u16 c, bool a, bool b)
{
  if (this->y0 == this->y1) fillCells(this->x0 * 8, this->x1 * 8 + 7, this->y0 * 16 + 15, this->y0 * 16 + 15, c, a, b);
  else if (this->y1 - this->y0 == 1) {
    int x0 = this->x0 * 8, x1 = right * 8 + 7, y0 = this->y0 * 16 + 15, y1 = this->y0 * 16 + 15;
    markNamesStandIn();                                                     // STAND-IN, see above
    fillCells(x0, x1, y0, y1, c, a, b);
    fillCells(left * 8, this->x1 * 8 + 7, this->y1 * 16 + 15, this->y1 * 16 + 15, c, a, b);
  }
  else if (this->y1 - this->y0 > 1)
    for (u8 r = this->y0; r <= this->y1; r++) {
      if (r == this->y0) fillCells(this->x0 * 8, right * 8 + 7, this->y0 * 16 + 15, this->y0 * 16 + 15, c, a, b);
      else if (r == this->y1) fillCells(left * 8, this->x1 * 8 + 7, this->y1 * 16 + 15, this->y1 * 16 + 15, c, a, b);
      else fillCells(left * 8, right * 8 + 7, r * 16 + 15, r * 16 + 15, c, a, b);
    }
}
// selects the cells from one place to another (STAND-IN)
inline void Selection::mark(u8 a, u8 b, u8 c, u8 d)
{
  fillSelection(0x7FFF, false, true);
  if (a >= left && b <= right && a <= right && b >= left && c >= top && d <= bottom && d >= top && c <= bottom) {
    if (c < d) { x0 = a; x1 = b; y0 = c; y1 = d; }
    else if (c == d) {
      if (a > b) { x0 = b; x1 = a; } else { x0 = a; x1 = b; }
      y0 = c; y1 = d;
    }
    else { x0 = b; x1 = a; y0 = d; y1 = c; }
    underlineAll(color);
  }
}

// inserts a character at the caret
ROM_BODY inline void Label::insertChar(u8 c)
{
  if (textLen < bufSize) {
    int i;
    strcpy(oldBuf, buf);
    for (i = 0; i < textEnd; i++) buf[i] = oldBuf[i];
    buf[i] = c;
    int n = textLen;
    for (i = textEnd; i < n; i++) { buf[i + 1] = oldBuf[i]; n = textLen; }
    buf[i + 1] = 0;
    textEnd++;
    textLen++;
  }
  if (hasSelection) caretMoved();
}

/* Label::setVisible: the flag of the label, of its mark (struct Selection: widget.h) and of its scroll bar; hidden text is erased.
   The erase is a function of its own, inlined late: GCC guesses the branches while it is still a call */
inline void Selection::eraseLate() { erase(); }
inline void Selection::show(bool v)
{
  visible = v;
  if (!v) eraseLate();
}
// shows or hides a label with its selection and scroll bar
void setLabelVisible(Label *l,bool v)
{
  l->visible = v;
  if (l->hasSelection) l->selection->show(v);
  if (v) {
    l->draw();
  }
  else l->eraseBox();
  if (l->hasScrollBar) {
    l->scrollBar->visible = v;
    l->scrollBar->draw();
    l->scrollBar->total = l->textLen;
    if (v) {
      l->scrollBar->held = false;
      l->scrollBar->heldFrames = 0;
    }
  }
}

// moves the selection: the old marks go, the new cells are marked
inline void Selection::setRange(const TextRange &n)
{
  underlineAll(0x7FFF);
  if (n.x0 >= left && n.x1 <= right && n.x0 <= right && n.x1 >= left && n.y0 >= top && n.y1 <= bottom && n.y1 >= top && n.y0 <= bottom) {
    if (n.y0 < n.y1) { TextRange r = {n.x0, n.x1, n.y0, n.y1}; range = r; }
    else if (n.y0 == n.y1) {
      TextRange r = {n.x0, n.x1, n.y0, n.y1};
      if (n.x0 > n.x1) { r.x0 = n.x1; r.x1 = n.x0; }
      range = r;
    }
    else { TextRange r = {n.x1, n.x0, n.y1, n.y0}; range = r; }
    underlineAll(color);
  }
}
inline void Selection::setSelection(u8 a, u8 b, u8 c, u8 d)
{
  TextRange n = {a, b, c, d};
  setRange(n);
}
// the caret moved: selects its cell
inline void Label::caretMoved()
{

  if (!hasSelection) return;
  draw();
  if (caretX == 0xFF && caretY == 0xFF) {
    selection->blinks = false;
    selection->unmark(0);
    return;
  }
  selection->blinks = true;
  selection->eraseLate();
  if (editable) {
    int x = caretX + caretOffset + 4;
    selection->setSelection(x, x, caretY, caretY);
  }
  else {
    u8 x = tileX + caretOffset;
    selection->mark(x, x, caretY, caretY);
  }
}

// shows the text from a position
inline void Label::showFrom(int p)
{
  if (textStart >= 0 && textStart <= textLen) textStart = p;
  eraseBox();
  drawText();
  drawBox();
  if (hasScrollBar) {
    scrollBar->pos = textStart;
    if (!scrollBar->held) scrollBar->draw();
  }
  if (hasSelection) caretMoved();
}

// the next screenful, if there is one
inline void Label::pageDown()
{
  if (more) {
    textStart += shown;
    if (textStart > textLen || __builtin_expect(gone_, 0)) textStart = textLen;   // STAND-IN: `gone_`, see above
    scroll(true);
  }
}
// a page forward (STAND-IN)
inline void Label::scrollOn()
{
  pageDown();
  if (hasScrollBar) {
    scrollBar->held = false;
    scrollBar->heldFrames = 0;
    scrollBar->pos = textStart;
    if (!scrollBar->held) scrollBar->draw();
  }
  if (hasSelection) caretMoved();
}

// Back from `start` to the middle of the rectangle, a line at a time: the last line break passed is where the page starts. An object with one
struct PageBack {
  Widget *t; char *&s; int &start;
  void walk()
  {
    uint last = 0;
    t->foundBreak = t->atBreak = false;
    t->pos = start;
    int row = 0;
    int sum = t->ty1 + t->ty0;
    int mid = sum >> 1;
    t->caretX = t->tx0; t->caretY = t->ty1;
    while (t->pos >= 0 && t->caretY >= mid) {
      int c = (u8)s[t->pos];
      if (c == '\n' || t->caretX > t->tx1 || t->pos == 0) {
        t->caretY--; t->caretX = t->tx0;
        bool nl = c == '\n' || t->pos == 0, atStart = t->pos == start;
        if (nl && !atStart) { last = t->pos; t->foundBreak = true; row = t->caretY; }
        else if (nl) t->atBreak = true;
      }
      else if (isLatin(c) || isThai(c)) t->caretX++;
      t->pos--;
    }
    if (t->foundBreak) {
      if (t->pos >= 0) { t->pos = last; t->caretY = row; }
      if (t->atBreak) { t->caretY = sum - 1 - t->caretY; t->textRow = t->caretY; }
    }
  }
};
inline void Widget::walkBack(char *s, int start) { PageBack back = {this, s, start}; back.walk(); }
// The page scrolls in from the back picture: at once, or row by row from the bottom in at most 60 frames.
inline void Widget::pageCopy(u16 x0, int y0, u16 x1, int y1)
{
  u16 *from = back, *to = px;
  u16 j = y0;
  for (y = y0; y <= y1; y++, j++)
    for (x = x0; x <= x1; x++) {
      dst = j * 256 + x;
      src = y * 256 + x;
      to[dst] = from[src];
    }
}
inline void Widget::pageRows(u16 x0, u16 y0, u16 x1, u16 y1)
{
  u16 *from = back, *to = px;
  u16 step = 1;
  int h = y1 - y0;
  if (h > 59) step = h / 60 + 1;
  gesture = -1;
  for (y = y1; y >= y0; y--) {
    for (x = x1; x >= x0; x--) {
      src = y * 256 + x;
      to[src] = from[src];
    }
    if (y % step == 0) swiWaitForVBlank();
  }
}
inline void Widget::pageBack(u16 x0, u16 y0, u16 x1, u16 y1)
{
  if (anim) pageRows(x0, y0, x1, y1);
  else pageCopy(x0, y0, x1, y1);
}
// the text scrolls up
inline void Label::scrollBack()
{
  Widget *w = this;
  char *s = buf;
  const int start = textStart - 1;
  walkBack(s, start);
  textStart = pos;
  if (textStart <= 0) textStart = 0; else textStart++;
  if (foundBreak && atBreak) scrollTextDown();
  else {
    canvas = bottomScreen + 1;
    eraseBox();
    drawText();
    u16 y0 = ty0 * 16 + 1, x0 = tx0 * 8 + 1, y1 = ty1 * 16 + 14, x1 = tx1 * 8 + 6;
    w->pageBack(x0, y0, x1, y1);
    if (w->onTop) canvas = &topScreen; else canvas = bottomScreen;
    drawBox();
  }
  if (hasScrollBar) {
    scrollBar->held = false;
    scrollBar->heldFrames = 0;
    scrollBar->pos = textStart;
    if (!scrollBar->held) scrollBar->draw();
  }
  if (hasSelection) caretMoved();
}

// reads the visible text aloud word by word, until the screen is touched
inline void Label::readAloud(Label *out)
{
  char *&word = spokenWord;
  Voice *&player = voice;
  short i = textStart;
  char *s = text;
  if (*s == 0) s = buf;
  gesture = -1;
  short n = 0;
  bool any = false;

  for (; i <= textStart + shown; i++) {
    if (i >= (u32)strlen(s) || touched()) break;
    if (s[i] == ' ' || s[i] == '\n') {
      word[n] = 0;
      if (out) { out->putText_ool(word); if (out->visible) drawLabel(out); }
      if (any) { playWord(player, word); any = false; }
      n = 0;
    }
    else {
      if (n < 0x80) { word[n] = s[i]; n++; }
      any = true;
    }
  }
  word[n] = 0;
  if (out) { out->putText_ool(word); out->draw(); }
  playWord(player, word);
}

inline void Dictionary::say_look(char *s, int from, int to)
{
  *key = 0;
  *line = 0;
  int j = 0;
  for (int i = from; i < to; i++) { line[j] = s[i]; j++; }
  line[j] = 0;
  if (*line > 0x7f) {
    if (thaiSoundIndex) { if (longestWord(line, index[4], names[4], 0x7075, "") < 0) *key = 0; }
    else if (thaiIndex) { if (longestWord(line, index[1], names[1], 0x7E6C, "") < 0) *key = 0; }
  }
  else {
    if (englishSoundIndex) { if (longestWord(line, index[5], names[5], 0xCE35, "") < 0) *key = 0; }
    else if (lexitronIndex) { if (longestWord(line, index[0], names[0], 0xCF13, "") < 0) *key = 0; }
  }
}
// the same for a text without spaces
inline void Label::readWordsAloud(Label *out)
{
  short i = textStart;
  char *s = text;
  if (*s == 0) s = buf;
  gesture = -1;

  while (i <= textStart + shown) {
    if (i >= (u32)strlen(s) || touchedNow()) break;
    Dictionary *d = dictionary;
    d->say_look(s, i, textStart + shown);
    char *w = d->key;
    if (*w) {
      i += strlen(w);
      if (out) { out->putText(w); if (out->visible) drawLabel(out); }
      playWord(voice, w);
      readGesture();
    }
    else i++;
  }
}

// a long press selects text
inline void Selection::blink()
{
  if (visible && blinks) {
    if (frames == 60) unmark(1);
    else if (frames == 120) underlineAll(color);
  }
}
inline void Label::longPressed()
{

  if (hasScrollBar) scrollBar->dragScrollBar();
  if (visible) {
    short g = gesture;
    if (g == 6) { pressed = false; strncpy(textCopy, text, 0x20); }
    locatePen(*this, fromOrigin);
    if (tileHit() || keepFocus) {
      if (keepFocus && g == -1) { tileY = 0; tileX = 0; }
      if (tileY >= ty0 && tileY <= ty1 && tileX >= tx0 && tileX <= tx1) {
        if (keepFocus && keepText && *text == 0) {
          pickWord(tileY, tileX, 1);
          keepText = false;
          pickedFirst = true;
        }
        else if (g == 4) pressed = true;
        else if (g == 0) {
          *text = 0;
          pickWord(tileY, tileX, 0);
          if (hasSelection) caretMoved();
        }
        else if (g == 1) scrollOn();
        else if (g == 2) scrollBack();
        else if (g == 5) {
          if (hasSelection) {
            selection->mark(penX, pressX, penY, pressY);
            copyCells(penX, pressX, penY, pressY);
          }
        }
      }
    }
  }
  if (hasSelection) selection->blink();
}

inline WordList::WordList(u8 x0, u8 x1, u8 y0, u8 y1) : Label(x0, x1, y0, y1) { words = new StringList; }

#define TIMES2(x) do { do { x } while (__builtin_expect(gone_, 0)); } while (__builtin_expect(gone_, 0));
#define TIMES3(x) do { TIMES2(x) } while (__builtin_expect(gone_, 0));
#define TIMES6(x) do { do { do { TIMES3(x) } while (__builtin_expect(gone_, 0)); } while (__builtin_expect(gone_, 0)); } while (__builtin_expect(gone_, 0));
#define TIMES12(x) do { do { do { do { do { do { TIMES6(x) } while (__builtin_expect(gone_, 0)); } while (__builtin_expect(gone_, 0)); } while (__builtin_expect(gone_, 0)); } while (__builtin_expect(gone_, 0)); } while (__builtin_expect(gone_, 0)); } while (__builtin_expect(gone_, 0));
#define RAISE(times, w, n) unsigned t; times(t = (unsigned)w >> n;) if (gone_) asm volatile("" :: "r"(t));
#define BIG "\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n"
inline short Label::charIndexAt(u8 y, u8 x)
{
  u8 row = y - ty0, col = x - tx0;
  short n = 0;
  u16 i;
  i = 0;
  if (row > 0) for (; i < row; i++) { TIMES3(unsigned t = i >> 6; if (gone_) asm("" :: "r"(t));) n += lineLen[i]; }   // STAND-IN: a count
  if (col < lineLen[i]) return n + col;
  return -1;
}
static inline u16 rowStartIndex(Label *w, u8 row)
{
  short n = 0;
  for (short i = 0; i < row; i++) n = (u16)(n + w->lineLen[i]);
  return n;
}
// STAND-INS of touchText and pickWord: tests of `gone_`, which nobody writes, so GCC folds them away after it has made its guesses; no code is left
static inline void nopStandIn() { if (gone_) asm volatile(BIG); }
static inline short lineEdgeStandIn(short j, short from) { if (j != 0) return from; nopStandIn(); from = 0; if (gone_) asm volatile(BIG); return from; }
// the word at a cell (byCell), or the one a row begins with, copied to `picked`
inline void Label::pickWordAt(u8 y, u8 x, bool byCell)
{
  *picked = 0;
  if (!byCell) { RAISE(TIMES3, this, 5) }   // STAND-IN: a count
  short p = byCell ? charIndexAt(y, x) : rowStartIndex(this, y - ty0);
  if (p == -1) return;
  p += textStart;
  short from = p;
  while (buf[from] < 10 && from <= textLen) { if (byCell && gone_) break; from++; }   // STAND-IN: odds
  short j = from;
  bool moved = false;
  while (buf[j] > 10 && buf[0] != 10 && j > 0) { moved = true; from = j; j--; }
  if (__builtin_expect(moved, 1)) from = lineEdgeStandIn(j, from);
  if ((unsigned)this >> 31 > 1) p = 0;   // STAND-IN: a copy that lives until copyprop
  if (!byCell) { unsigned q = (unsigned)this, t = q; t = q << t; t = q >> t; t = q << t; t = q >> t; t = q << t; t = q >> t; t = q << t; if (q >> 31 > 1) asm volatile("" :: "r"(t)); }   // STAND-IN: names that die when vrp1 folds the test
  short to = p;
  while (buf[to] != 10 && buf[to] != 0 && to <= textLen) to++;
  short i;
  for (i = 0; from <= to; i++, from++) picked[i] = buf[from];
  { unsigned q = (int)p, t = q; t = q >> t; if (gone_) asm volatile("" :: "r"(t)); }   // STAND-IN: one name
  picked[i - 1] = 0;
}
// pageDown() with scrollTextUp called
inline void Label::pageDownByCall()
{
  if (more) {
    { RAISE(TIMES3, this, 4) }   // STAND-IN: a count
    textStart += shown;
    if (textStart > textLen) textStart = textLen;
    scrollTextUp();
  }
}
__attribute__((always_inline)) inline void Label::syncLink()
{
  if (hasScrollBar) {
    scrollBar->held = false;
    scrollBar->heldFrames = 0;
    scrollBar->pos = textStart;
    if (!scrollBar->held) scrollBar->draw();
  }
}
static inline void pickRowStart(Label *w, u8 y, u8 x)
{
  w->pickWordAt(y, x, false);
}
static inline void oddsStandIn(Label *w) { if (gone_) asm volatile(BIG :: "r"(w)); }
// is the pen on the screen: tileHit(), its two tests under conditions that are always and never true (STAND-IN: odds)
inline bool Label::penOnLabel()
{
  if (gone_ == 5) return true;
  if (gone_ == 0) { locatePen(*this, fromOrigin); if (tileX == -1) return false; }
  if (tileY == -1) return false;
  return true;
}
inline void Label::touchText()
{
  if (!penOnLabel()) if (!keepFocus) return;
  { RAISE(TIMES2, this, 2) }   // STAND-IN: a count
  if (keepFocus) switch (gesture) { case -1: tileX = tileY = 0; }
  if (tileY >= ty0) {
    RAISE(TIMES12, this, 1)   // STAND-IN: a count
    if (tileY <= ty1 && tileX >= tx0 && tileX <= tx1) {
    if (keepFocus && keepText) {
      { unsigned t; TIMES3(t = (unsigned)this >> 3; if (gone_ == 5) break;) if (gone_) asm volatile("" :: "r"(t)); }   // STAND-IN: a count
      pickWordAt(tileY, tileX, true);
      keepText = false;
    }
    if (gesture == 0) { pickRowStart(this, tileY, tileX); if (gone_) asm volatile(""); }   // STAND-IN: odds
    else {
      if (gesture == 1) {
        oddsStandIn(this); if (__builtin_expect(*(void **)(*(int *)this + 4) == (void *)&Label::scrollOn, 1)) {   /* GCC's guess at the virtual call, inlined */
          pageDownByCall();
          syncLink();
          { unsigned a = textStart, b = shown, c = textLen, t = a >> a; if ((a + b) + c != (a + c) + b) asm volatile("" :: "r"(t)); }   // STAND-IN: names that die behind PRE
          if (hasSelection) caretMoved();
        }
        else scrollOn();
      }
      else if (gesture == 2) scrollBack();
    }
  } }
}
// the pen on a label: a tap picks a word, a swipe scrolls (STAND-IN)
inline void Label::handleTouch()
{
  if (hasScrollBar) scrollBar->dragScrollBar();
  if (visible) {
  touchText();
  }
  { unsigned q = (unsigned)this, t = q; t = q >> t; t = q << t; t = q >> t; t = q << t; t = q >> t; if (gone_) asm volatile("" :: "r"(t)); }   // STAND-IN: names that die before vrp1
}
#undef BIG
#undef RAISE
#undef TIMES12
#undef TIMES6
#undef TIMES3
#undef TIMES2

