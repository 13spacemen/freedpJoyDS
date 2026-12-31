#include "input.h"
#include <stdlib.h>

Gesture gesture;
bool penDown;
int heldFrames;
int penX, penY;
int tileX, tileY;
u8 frames;

static bool longPress;
static int downX, downY;     // where the pen came down

void readGesture()
{
  touchPosition touch;
  touchRead(&touch);
  if (touch.px || touch.py) {
    penX = touch.px;
    penY = touch.py;
    if (!penDown) {
      penDown = true;
      heldFrames = 0;
      downX = penX;
      downY = penY;
    }
    if (heldFrames >= 60) {
      gesture = longPress ? Hold : LongPress;
      longPress = true;
    }
  }
  else if (penDown) {
    penDown = false;
    if (longPress) {
      longPress = false;
      gesture = LongPressEnd;
      return;
    }
    int dx = penX - downX, dy = penY - downY;
    penX = downX;
    penY = downY;
    if (abs(dx) <= 4 && abs(dy) <= 4) gesture = Tap;
    else if (dy > 4) gesture = SwipeDown;
    else if (dy < -4) gesture = SwipeUp;
  }
}

bool screenTouched()
{
  touchPosition touch;
  touchRead(&touch);
  return touch.px != 0 || touch.py != 0;
}
