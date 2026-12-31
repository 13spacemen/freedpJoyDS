#include "ask_box.h"
#include "gfx.h"
#include "input.h"

AskBox::AskBox() : Label(5, 30, 4, 9)
{
  tx0++;
  tx1--;
  ty0++;
  ty1--;
  setColors(0x295f, White);
}

void AskBox::ask(const char *question)
{
  answer = None;
  putText(question);
  visible = true;
  draw();
  drawButtons();
  gesture = NoGesture;
}

void AskBox::close()
{
  answer = None;
  hide();
}

// " ok  cancel" in the last row
void AskBox::drawButtons()
{
  hline(by1 * 16, (bx1 - 5) * 8, bx1 * 8 + 7, Black);
  hline(by1 * 16, (bx1 - 10) * 8, (bx1 - 6) * 8 - 1, Black);
  const char *text = " ok ";
  for (int i = 0; i < 4; i++) glyph(bx1 - 10 + i, by1, text[i] - ' ', latinTiles, 0x295f, frameColor, false, true);
  text = "cancel";
  for (int i = 0; i < 6; i++) glyph(bx1 - 5 + i, by1, text[i] - ' ', latinTiles, 0x295f, frameColor, false, true);
}

void AskBox::handlePen()
{
  if (!visible || gesture == NoGesture) return;
  locatePen();
  if (tileY == by1 - 1 || tileY == by1) {
    if (tileX >= bx1 - 5 && tileX <= bx1) answer = Cancel;
    else if (tileX >= bx1 - 10 && tileX < bx1 - 6) answer = Ok;
  }
  gesture = NoGesture;
}
