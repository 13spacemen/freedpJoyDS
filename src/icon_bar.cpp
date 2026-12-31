#include "icon_bar.h"
#include "input.h"

IconBar::IconBar(u8 x0, u8 x1, u8 y0, u8 y1, int height) : Widget(x0, x1, y0, y1), height(height)
{
}

void IconBar::show()
{
  visible = true;
  draw();
}

void IconBar::draw()
{
  if (!visible) return;
  eraseBox();
  int x = tx0 * 8;
  for (const u16 *picture : pictures) {
    drawImage(picture, x, ty0 * 16, Width, height);
    x += Width;
  }
  for (uint i = 0; i <= pictures.size(); i++) vline(tx0 * 8 + Width * (i + 1), ty0 * 16 + 2, ty1 * 16 + 13, lineColor);
  drawBox();
}

int IconBar::tappedIcon()
{
  if (!visible || !penInside()) return None;
  int icon = (tileX - tx0) * 8 / Width;
  hover = penDown ? icon : None;
  return gesture == Tap ? icon : None;
}
