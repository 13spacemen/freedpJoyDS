

// the keys of the Latin page
inline void KeyPad::buildLetterPage()
{
  rows[0][0] = (Key){'1', '!', 0, 0};
  rows[0][1] = (Key){'2', '@', 3, 0};
  rows[0][2] = (Key){'3', '#', 6, 0};
  rows[0][3] = (Key){'4', '$', 9, 0};
  rows[0][4] = (Key){'5', '%', 12, 0};
  rows[0][5] = (Key){'6', '^', 15, 0};
  rows[0][6] = (Key){'7', '&', 18, 0};
  rows[0][7] = (Key){'8', '*', 21, 0};
  rows[0][8] = (Key){'9', '(', 24, 0};
  rows[0][9] = (Key){'0', ')', 27, 0};
  rows[0][10] = (Key){'-', '_', 30, 0};
  rows[0][11] = (Key){' ', ' ', 32, 0};
  rows[1][0] = (Key){'q', 'Q', 1, 0};
  rows[1][1] = (Key){'w', 'W', 4, 0};
  rows[1][2] = (Key){'e', 'E', 7, 0};
  rows[1][3] = (Key){'r', 'R', 10, 0};
  rows[1][4] = (Key){'t', 'T', 13, 0};
  rows[1][5] = (Key){'y', 'Y', 16, 0};
  rows[1][6] = (Key){'u', 'U', 19, 0};
  rows[1][7] = (Key){'i', 'I', 22, 0};
  rows[1][8] = (Key){'o', 'O', 25, 0};
  rows[1][9] = (Key){'p', 'P', 28, 0};
  rows[1][10] = (Key){' ', ' ', 31, 0};
  rows[2][0] = (Key){'a', 'A', 0, 0};
  rows[2][1] = (Key){'s', 'S', 3, 0};
  rows[2][2] = (Key){'d', 'D', 6, 0};
  rows[2][3] = (Key){'f', 'F', 9, 0};
  rows[2][4] = (Key){'g', 'G', 12, 0};
  rows[2][5] = (Key){'h', 'H', 15, 0};
  rows[2][6] = (Key){'j', 'J', 18, 0};
  rows[2][7] = (Key){'k', 'K', 21, 0};
  rows[2][8] = (Key){'l', 'L', 24, 0};
  rows[2][9] = (Key){';', ':', 27, 0};
  rows[2][10] = (Key){'\'', '"', 30, 0};
  rows[2][11] = (Key){' ', ' ', 32, 0};
  rows[3][0] = (Key){'z', 'Z', 0, 0};
  rows[3][1] = (Key){'x', 'X', 2, 0};
  rows[3][2] = (Key){'c', 'C', 5, 0};
  rows[3][3] = (Key){'v', 'V', 8, 0};
  rows[3][4] = (Key){'b', 'B', 11, 0};
  rows[3][5] = (Key){'n', 'N', 14, 0};
  rows[3][6] = (Key){'m', 'M', 17, 0};
  rows[3][7] = (Key){',', '<', 20, 0};
  rows[3][8] = (Key){'.', '>', 23, 0};
  rows[3][9] = (Key){'/', '?', 26, 0};
  rows[3][10] = (Key){0, 0, 29, 1};
  rows[3][11] = (Key){' ', ' ', 32, 0};
  rows[4][0] = (Key){3, 3, 0, 1};
  rows[4][1] = (Key){5, 5, 4, 1};
  rows[4][2] = (Key){4, 4, 7, 1};
  rows[4][3] = (Key){7, 7, 18, 1};
  rows[4][4] = (Key){6, 6, 21, 1};
  rows[4][5] = (Key){2, 2, 25, 1};
  rows[4][6] = (Key){' ', ' ', 32, 0};
  count[0] = 11;
  count[1] = 10;
  count[2] = 11;
  count[3] = 11;
  count[4] = 6;
}

// the keys of the Thai page
inline void KeyPad::buildThaiPage()
{
  rows2[0][0] = (Key){'/', 0xf1, 0, 0};
  rows2[0][1] = (Key){'-', 0xf2, 3, 0};
  rows2[0][2] = (Key){0xc0, 0xf3, 6, 0};
  rows2[0][3] = (Key){0xb6, 0xf4, 9, 0};
  rows2[0][4] = (Key){0xd8, 0xd9, 12, 0};
  rows2[0][5] = (Key){0xd6, 0xdf, 15, 0};
  rows2[0][6] = (Key){0xa4, 0xf5, 18, 0};
  rows2[0][7] = (Key){0xb5, 0xf6, 21, 0};
  rows2[0][8] = (Key){0xa8, 0xf7, 24, 0};
  rows2[0][9] = (Key){0xa2, 0xf8, 27, 0};
  rows2[0][10] = (Key){0xaa, 0xf9, 30, 0};
  rows2[0][11] = (Key){' ', ' ', 32, 0};
  rows2[1][0] = (Key){0xe4, '"', 0, 0};
  rows2[1][1] = (Key){0xd3, 0xae, 2, 0};
  rows2[1][2] = (Key){0xbe, 0xb1, 5, 0};
  rows2[1][3] = (Key){0xd0, 0xb8, 8, 0};
  rows2[1][4] = (Key){0xd1, 0xed, 11, 0};
  rows2[1][5] = (Key){0xd5, 0xea, 14, 0};
  rows2[1][6] = (Key){0xc3, 0xb3, 17, 0};
  rows2[1][7] = (Key){0xb9, 0xcf, 20, 0};
  rows2[1][8] = (Key){0xc2, 0xad, 23, 0};
  rows2[1][9] = (Key){0xba, 0xb0, 26, 0};
  rows2[1][10] = (Key){0xc5, ',', 29, 0};
  rows2[1][11] = (Key){' ', ' ', 32, 0};
  rows2[2][0] = (Key){0xbf, 0xc4, 0, 0};
  rows2[2][1] = (Key){0xcb, 0xa6, 3, 0};
  rows2[2][2] = (Key){0xa1, 0xae, 6, 0};
  rows2[2][3] = (Key){0xb4, 0xe2, 9, 0};
  rows2[2][4] = (Key){0xe0, 0xac, 12, 0};
  rows2[2][5] = (Key){0xe9, 0xe7, 15, 0};
  rows2[2][6] = (Key){0xe8, 0xeb, 18, 0};
  rows2[2][7] = (Key){0xd2, 0xc9, 21, 0};
  rows2[2][8] = (Key){0xca, 0xc8, 24, 0};
  rows2[2][9] = (Key){0xc7, 0xab, 27, 0};
  rows2[2][10] = (Key){0xa7, '.', 30, 0};
  rows2[2][11] = (Key){' ', ' ', 32, 0};
  rows2[3][0] = (Key){0xbc, '(', 0, 0};
  rows2[3][1] = (Key){0xbb, ')', 2, 0};
  rows2[3][2] = (Key){0xe1, 0xa9, 5, 0};
  rows2[3][3] = (Key){0xcd, 0xce, 8, 0};
  rows2[3][4] = (Key){0xd4, 0xda, 11, 0};
  rows2[3][5] = (Key){0xd7, 0xec, 14, 0};
  rows2[3][6] = (Key){0xb7, '?', 17, 0};
  rows2[3][7] = (Key){0xc1, 0xb2, 20, 0};
  rows2[3][8] = (Key){0xe3, 0xcc, 23, 0};
  rows2[3][9] = (Key){0xbd, 0xc6, 26, 0};
  rows2[3][10] = (Key){0, 0, 29, 1};
  rows2[3][11] = (Key){' ', ' ', 32, 0};
  rows2[4][0] = (Key){3, 3, 0, 1};
  rows2[4][1] = (Key){5, 5, 4, 1};
  rows2[4][2] = (Key){4, 4, 7, 1};
  rows2[4][3] = (Key){7, 7, 18, 1};
  rows2[4][4] = (Key){6, 6, 21, 1};
  rows2[4][5] = (Key){2, 2, 25, 1};
  rows2[4][6] = (Key){' ', ' ', 32, 0};
  count2[0] = 11;
  count2[1] = 11;
  count2[2] = 11;
  count2[3] = 11;
  count2[4] = 6;
}

inline KeyPad::KeyPad(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1)
{
  rows[0] = new Key[12];
  rows[1] = new Key[11];
  rows[2] = new Key[12];
  rows[3] = new Key[12];
  rows[4] = new Key[7];
  rows2[0] = new Key[12];
  rows2[1] = new Key[12];
  rows2[2] = new Key[12];
  rows2[3] = new Key[12];
  rows2[4] = new Key[7];
  ch = -1;
  last = -1;
  shift = false;
  page2 = false;
  hasText = false;
  buildLetterPage();
  buildThaiPage();
  field = 0;
  rowHeight = 1;
  color = 0x77BD;
  frameColor = 0;
  fg = 0;
  bg = 0x77BD;
}

// draws one row of keys (STAND-IN)
// a vowel or tone mark that stands higher when it is alone on a key
static inline bool isAbove(u8 c) { if (c == 0xD1 || (c >= 0xD4 && c <= 0xD7) || (c >= 0xE7 && c <= 0xEC)) return true; return false; }
#define PIECE(dx, i) drawCharOver(*this, (u8)(x + (dx)), row, i, keycapsFont, fg, bg, underline)
inline void KeyPad::drawKeyRow(Key *keys, u8 n, u8 row, u16 ink)
{
  u8 right = tx0 + keys[n].x;

  for (u8 i = 0; i < n; i++) {
    u8 x = tx0 + keys[i].x;
    yOff = 1;
    if (keys[i].special == 1) {
      if (keys[i].c == 0) { PIECE(0, 1); PIECE(1, 0x12); PIECE(2, 0x23); }
      else if (keys[i].c == 1) { PIECE(0, 0x34); PIECE(1, 0x45); }
      else if (keys[i].c == 2) { PIECE(0, 0x56); PIECE(1, 0x67); PIECE(2, 0x78); PIECE(3, 0x89); }
      else if (keys[i].c == 3) { PIECE(0, 0x9a); PIECE(1, 0xab); }
      else if (keys[i].c == 4) { PIECE(4, 0xef); PIECE(5, 0x100); PIECE(6, 0x111); }
      else if (keys[i].c == 5) { PIECE(0, 0x122); PIECE(1, 0x133); }
      else if (keys[i].c == 6) { PIECE(0, 0xcd); PIECE(1, 0xde); }
      else if (keys[i].c == 7) { PIECE(0, 0x144); PIECE(1, 0x155); PIECE(2, 0x166); }
      else if (keys[i].c == 9) { PIECE(0, 0x1bb); PIECE(1, 0x1cc); }
      else if (keys[i].c == 10) { PIECE(0, 0x177); PIECE(1, 0x188); }
      else if (keys[i].c == 11) { PIECE(0, 0x199); PIECE(1, 0x1aa); }
    }
    else {
      u8 c;
      u8 up = 0;
      plainFg = ink;
      fg = ink;
      if (shift) c = keys[i].shifted; else c = keys[i].c;
      if (isAbove(c)) up = 4;
      xOff = 8;
      yOff = up;
      putCharOver(x, row, c, ink, bg, underline);
      xOff = 0;
      yOff = 0;
    }
    int bottom = row + rowHeight - 1;
    // The closure keeps what it takes in memory until after inlining: that numbers it late, which decides two loop-end compares. The author's own form is not known.
    [&]{ vline(x * 8, row * 16, bottom * 16 + 15, frameColor); }();
  }
  drawRow(this, row * 16, tx0 * 8, tx1 * 8 + 7, frameColor);
  drawColumn(this, right * 8, row * 16, (row + rowHeight) * 16 - 1, frameColor);
}
#undef PIECE

// draws the keyboard
inline void KeyPad::drawKeyboard()
{
  if (visible) {
    eraseBox();
    if (!page2) {
      drawKeyRow(rows[0], count[0], ty0, 0);
      drawKeyRow(rows[1], count[1], ty0 + rowHeight, 0);
      drawKeyRow(rows[2], count[2], ty0 + rowHeight * 2, 0);
      drawKeyRow(rows[3], count[3], ty0 + rowHeight * 3, 0);
      drawKeyRow(rows[4], count[4], ty0 + rowHeight * 4, 0);
    }
    else {
      drawKeyRow(rows2[0], count2[0], ty0, 0);
      drawKeyRow(rows2[1], count2[1], ty0 + rowHeight, 0);
      drawKeyRow(rows2[2], count2[2], ty0 + rowHeight * 2, 0);
      drawKeyRow(rows2[3], count2[3], ty0 + rowHeight * 3, 0);
      drawKeyRow(rows2[4], count2[4], ty0 + rowHeight * 4, 0);
    }
  }
}

struct KeyGuard { KeyGuard() {} ~KeyGuard() {} };
// the delete key's work without the redraw
static inline void cutText(Label *const &w)
{
  if (w->textLen > 0) {
    for (u16 i = w->textEnd; i < w->textLen; i++) w->buf[i] = w->buf[i + 1];
    if (w->textEnd < w->textLen) w->textLen--;
  }
}
// the pen on the keyboard, and characters that come in another way
inline void Label::redrawField() { if (hasSelection) caretMoved(); }
inline void Label::backspace()
{
  if (textLen > 0 && textEnd > 0) {
    for (u16 i = textEnd - 1; i < textLen; i++) buf[i] = buf[i + 1];
    if (textLen > 0) textLen--;
    if (textEnd > 0) textEnd--;
  }
  if (hasSelection) caretMoved();
}
inline void Label::del()
{
  cutText(this);
  if (hasSelection) caretMoved();
}
inline void Label::clear()
{
  putText_ool("");
  if (hasSelection > 0) redrawField();
}
// the key rows were tapped
inline bool KeyPad::hit() { return tileHit() > 0 && tapped && tileY >= ty0 && tileY <= ty1; }
// what a key does
struct KeyTap {
  KeyPad *k;
  void press()
  {
    if (k->ch == 0) { if (k->field) k->field->backspace(); }
    else if (k->ch == 3) { if (k->shift) k->shift = false; else k->shift = true; k->drawKeyboard(); }
    else if (k->ch == 4) { if (k->field) k->field->insertChar(' '); }
    else if (k->ch == 5) {
      bool second;
      u16 ink;
      if (!k->page2) { second = true; ink = 0x2bea; } else { second = false; ink = 0; }
      k->fg = ink;
      k->page2 = second;
      k->drawKeyboard();
    }
    else if (k->ch == 6) { if (k->field) k->field->del(); }
    else if (k->ch == 7) { if (k->field) k->field->clear(); }
    else if (k->ch != 10) {
      if (k->ch == 11) {
        if (k->field) { k->field->insertChar('.'); k->field->insertChar('c'); k->field->insertChar('o'); k->field->insertChar('m'); }
      }
      else if (k->ch > ' ') { if (k->field) k->field->insertChar(k->ch); }
    }
    else if (k->field) { k->field->insertChar('w'); k->field->insertChar('w'); k->field->insertChar('w'); k->field->insertChar('.'); }
    if (k->shift && k->ch > ' ') { k->shift = false; k->drawKeyboard(); }
  }
};
inline void KeyPad::handleKeys()
{
  KeyGuard guard;

  tapped = false;
  if (gesture == 0) tapped = true;
  if (gesture == 5 && frames % 10 == 0) tapped = true;   // held down: the key repeats
  if (typedKey) {
    ch = typedKey;
    if (ch == 8) { field->backspace(); ch = 0; }
    else if (ch == 0x7f) { field->del(); ch = 6; }
    else if (ch == ' ') field->insertChar(' ');
    else if (ch == 13) ch = 2;
    else if (isLatin(ch)) { page2 = false; drawKeyboard(); field->insertChar(ch); }
    else if (isThai(ch)) { page2 = true; drawKeyboard(); field->insertChar(ch); }
    typedKey = 0;
  }
  if (!visible) return;
  locatePen(*this, fromOrigin);
  if (hit() > 0) {
    int line = tileY - ty0;
    if (tileY == ty0) {
      if (!page2) { row = rows[0]; n = count[0]; } else { row = rows2[0]; n = count2[0]; }
    }
    else if (line == 1) {
      if (!page2) { row = rows[1]; n = count[1]; } else { row = rows2[1]; n = count2[1]; }
    }
    else if (line == 2) {
      if (!page2) { row = rows[2]; n = count[2]; } else { row = rows2[2]; n = count2[2]; }
    }
    else if (line == 3) {
      if (!page2) { row = rows[3]; n = count[3]; } else { row = rows2[3]; n = count2[3]; }
    }
    else if (line == 4) {
      if (!page2) { row = rows[4]; n = count[4]; } else { row = rows2[4]; n = count[4]; }   // a slip: count2 is meant
    }
    i = 0;
    while (tileX >= row[i].x + tx0 && i <= n) {
      if (shift) ch = row[i].shifted; else ch = row[i].c;
      i++;
    }
    KeyTap key = {this};
    key.press();
  }
}

