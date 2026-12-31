#include "scroll_bar.h"
#include "gfx.h"
#include "input.h"
#include "label.h"

ScrollBar::ScrollBar(Label *target, u8 x, u8 y0, u8 y1) : Widget(x, x, y0, y1), target(target)
{
}

void ScrollBar::draw()
{
  if (!visible || faded) return;
  eraseBox();

  int thumb = 0;
  if (total > 0) thumb = (trackBottom() - trackTop()) * ((float)pos / total) + trackTop();
  if (thumb < trackTop()) thumb = trackTop();
  fillRect(tx0 * 8 + 2, tx0 * 8 + 5, thumb - 1, thumb + 2, Black);

  glyph(tx0, ty0, 1, symbolsTiles, 0x3def, White);
  glyph(tx0, ty1, 0, symbolsTiles, 0x3def, White);
  drawBox();
  hline(ty0 * 16 + 15, tx0 * 8 + 2, tx0 * 8 + 5, frameColor);
  hline(ty1 * 16, tx0 * 8 + 2, tx0 * 8 + 5, frameColor);
}

void ScrollBar::moveTo(int p)
{
  pos = p;
  draw();
}

void ScrollBar::wake()
{
  faded = false;
  idle = 0;
}

void ScrollBar::handlePen()
{
  if (!visible || faded) return;

  if (penInside() && gesture == Tap) {
    idle = 0;
    if (tileY == ty0) target->scrollBack();
    else if (tileY == ty1) target->scrollOn();
    else {
      int y = penY - trackTop(), height = trackBottom() - trackTop();
      if (y > height) pos = total;
      else if (y < 0 || total == 0) pos = 0;
      else pos = (float)y / height * total;
      target->showFrom(pos);
    }
  }

  if (fades) {
    if (frames == 120) idle++;
    if (idle > 2) {
      faded = true;
      fillRect(tx0 * 8, tx0 * 8 + 6, ty0 * 16 + 1, ty1 * 16 + 14, White);
    }
  }
}
