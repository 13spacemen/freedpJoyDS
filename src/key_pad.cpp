#include "key_pad.h"
#include "gfx.h"
#include "input.h"
#include "text.h"

// The keys of a row from left to right; the last entry only has the right edge of the row.
static const Key latinKeys[5][12] = {
  {{'1', '!', 0}, {'2', '@', 3}, {'3', '#', 6}, {'4', '$', 9}, {'5', '%', 12}, {'6', '^', 15},
    {'7', '&', 18}, {'8', '*', 21}, {'9', '(', 24}, {'0', ')', 27}, {'-', '_', 30}, {0, 0, 32}},
  {{'q', 'Q', 1}, {'w', 'W', 4}, {'e', 'E', 7}, {'r', 'R', 10}, {'t', 'T', 13}, {'y', 'Y', 16},
    {'u', 'U', 19}, {'i', 'I', 22}, {'o', 'O', 25}, {'p', 'P', 28}, {0, 0, 31}},
  {{'a', 'A', 0}, {'s', 'S', 3}, {'d', 'D', 6}, {'f', 'F', 9}, {'g', 'G', 12}, {'h', 'H', 15},
    {'j', 'J', 18}, {'k', 'K', 21}, {'l', 'L', 24}, {';', ':', 27}, {'\'', '"', 30}, {0, 0, 32}},
  {{'z', 'Z', 0}, {'x', 'X', 2}, {'c', 'C', 5}, {'v', 'V', 8}, {'b', 'B', 11}, {'n', 'N', 14},
    {'m', 'M', 17}, {',', '<', 20}, {'.', '>', 23}, {'/', '?', 26},
    {KeyPad::Backspace, KeyPad::Backspace, 29, true}, {0, 0, 32}},
  {{KeyPad::Shift, KeyPad::Shift, 0, true}, {KeyPad::SwitchPage, KeyPad::SwitchPage, 4, true},
    {KeyPad::Space, KeyPad::Space, 7, true}, {KeyPad::Clear, KeyPad::Clear, 18, true},
    {KeyPad::Delete, KeyPad::Delete, 21, true}, {KeyPad::Enter, KeyPad::Enter, 25, true}, {0, 0, 32}},
};
static const u8 latinCount[5] = {11, 10, 11, 11, 6};

// the characters are in TIS-620
static const Key thaiKeys[5][12] = {
  {{'/', 0xf1, 0}, {'-', 0xf2, 3}, {0xc0, 0xf3, 6}, {0xb6, 0xf4, 9}, {0xd8, 0xd9, 12}, {0xd6, 0xdf, 15},
    {0xa4, 0xf5, 18}, {0xb5, 0xf6, 21}, {0xa8, 0xf7, 24}, {0xa2, 0xf8, 27}, {0xaa, 0xf9, 30}, {0, 0, 32}},
  {{0xe4, '"', 0}, {0xd3, 0xae, 2}, {0xbe, 0xb1, 5}, {0xd0, 0xb8, 8}, {0xd1, 0xed, 11}, {0xd5, 0xea, 14},
    {0xc3, 0xb3, 17}, {0xb9, 0xcf, 20}, {0xc2, 0xad, 23}, {0xba, 0xb0, 26}, {0xc5, ',', 29}, {0, 0, 32}},
  {{0xbf, 0xc4, 0}, {0xcb, 0xa6, 3}, {0xa1, 0xae, 6}, {0xb4, 0xe2, 9}, {0xe0, 0xac, 12}, {0xe9, 0xe7, 15},
    {0xe8, 0xeb, 18}, {0xd2, 0xc9, 21}, {0xca, 0xc8, 24}, {0xc7, 0xab, 27}, {0xa7, '.', 30}, {0, 0, 32}},
  {{0xbc, '(', 0}, {0xbb, ')', 2}, {0xe1, 0xa9, 5}, {0xcd, 0xce, 8}, {0xd4, 0xda, 11}, {0xd7, 0xec, 14},
    {0xb7, '?', 17}, {0xc1, 0xb2, 20}, {0xe3, 0xcc, 23}, {0xbd, 0xc6, 26},
    {KeyPad::Backspace, KeyPad::Backspace, 29, true}, {0, 0, 32}},
  {{KeyPad::Shift, KeyPad::Shift, 0, true}, {KeyPad::SwitchPage, KeyPad::SwitchPage, 4, true},
    {KeyPad::Space, KeyPad::Space, 7, true}, {KeyPad::Clear, KeyPad::Clear, 18, true},
    {KeyPad::Delete, KeyPad::Delete, 21, true}, {KeyPad::Enter, KeyPad::Enter, 25, true}, {0, 0, 32}},
};
static const u8 thaiCount[5] = {11, 11, 11, 11, 6};

// How a command's key is drawn: characters of keycapsTiles, from a column of the key on.
struct Keycap { u8 column, first, count; };
static Keycap keycap(int command)
{
  switch (command) {
  case KeyPad::Backspace:  return {0, 0, 3};
  case KeyPad::Enter:      return {0, 5, 4};
  case KeyPad::Shift:      return {0, 9, 2};
  case KeyPad::Space:      return {4, 14, 3};
  case KeyPad::SwitchPage: return {0, 17, 2};
  case KeyPad::Delete:     return {0, 12, 2};
  case KeyPad::Clear:      return {0, 19, 3};
  default:                 return {0, 0, 0};
  }
}

// Thai vowels and tone marks above a letter; alone on a key they are moved down a little
static bool isAboveLetter(u8 c)
{
  return c == 0xd1 || (c >= 0xd4 && c <= 0xd7) || (c >= 0xe7 && c <= 0xec);
}

KeyPad::KeyPad(u8 x0, u8 x1, u8 y0, u8 y1, Label *field) : Widget(x0, x1, y0, y1), field(field)
{
  color = FieldColor;
  frameColor = Black;
}

const Key *KeyPad::rowKeys(int row, int *count)
{
  *count = thai ? thaiCount[row] : latinCount[row];
  return thai ? thaiKeys[row] : latinKeys[row];
}

void KeyPad::show()
{
  visible = true;
  draw();
}

void KeyPad::draw()
{
  if (!visible) return;
  eraseBox();
  for (int row = 0; row < Rows; row++) drawRow(row);
}

void KeyPad::drawRow(int row)
{
  int count;
  const Key *keys = rowKeys(row, &count);
  int cy = ty0 + row;
  for (int i = 0; i < count; i++) {
    int cx = tx0 + keys[i].x;
    if (keys[i].special) {
      Keycap cap = keycap(keys[i].c);
      yOff = 1;
      for (int k = 0; k < cap.count; k++)
        glyph(cx + cap.column + k, cy, cap.first + k, keycapsTiles, Black, FieldColor, false, true);
    }
    else {
      u8 c = shift ? keys[i].shifted : keys[i].c;
      xOff = 8;
      yOff = isAboveLetter(c) ? 4 : 0;
      putChar(cx, cy, c, Black, FieldColor, false, true);
    }
    xOff = yOff = 0;
    vline(cx * 8, cy * 16, cy * 16 + 15, frameColor);
  }
  hline(cy * 16, tx0 * 8, tx1 * 8 + 7, frameColor);
  vline((tx0 + keys[count].x) * 8, cy * 16, cy * 16 + 15, frameColor);
}

int KeyPad::takeKey()
{
  last = typed;
  typed = None;
  return last;
}

void KeyPad::startField()
{
  field->putText("");
  field->insertChar(last);
}

void KeyPad::handlePen()
{
  if (!visible || !penInside()) return;
  bool repeat = gesture == Hold && frames % 10 == 0;
  if (gesture != Tap && !repeat) return;

  int count;
  const Key *keys = rowKeys(tileY - ty0, &count);
  int x = tileX - tx0;
  if (x < keys[0].x || x >= keys[count].x) return;
  int i = 0;
  while (x >= keys[i + 1].x) i++;
  typed = shift ? keys[i].shifted : keys[i].c;
  press();
}

void KeyPad::press()
{
  switch (typed) {
  case Backspace: field->backspace(); break;
  case Delete: field->deleteChar(); break;
  case Clear: field->putText(""); break;
  case Space: field->insertChar(' '); break;
  case Enter: break;         // for the page
  case Shift:
    shift = !shift;
    draw();
    break;
  case SwitchPage:
    thai = !thai;
    draw();
    break;
  default:
    field->insertChar(typed);
    if (shift) {
      shift = false;
      draw();
    }
  }
}
