
void emptyA(void)
{

  return;
}

void emptyB(void)
{

  return;
}

// replaces the label's text
inline void Label::putText(const char *s)
{
  *buf = 0;
  appendText(buf, bufSize, s);
  textEnd = textLen = strlen(buf);
  textStart = 0;
  if (visible && hasScrollBar) {
    scrollBar->total = textLen;
    scrollBar->pos = 0;
    if (!scrollBar->held) scrollBar->draw();
  }
  if (hasSelection) caretMoved();
}
inline void Label::putText_ool(const char *s) { putText(s); }
// turns the pen's movement into a gesture: tap, swipe up or down, long press
void readGesture(void)
{
  touchRead(&touch);
  if (touch.px || touch.py) {
    cursor.x = touch.px;
    cursor.y = touch.py;
    if (!touchHeld) {
      heldFrames = 0;
      fromX = touch.px;
      fromY = touch.py;
      touchHeld = true;
      downX = touch.px;
      downY = touch.py;
    }
    lastY = touch.py;
    lastX = touch.px;
    if (heldFrames >= 60) {
      if (!longPress) { longPress = true; gesture = 4; }
      else gesture = 5;
    }
  }
  else if (touchHeld > 0) {
    touchHeld = false;
    upX = lastX;
    upY = lastY;
    if (!longPress) {
      cursor.x = downX;
      cursor.y = downY;
      lastX = 0;
      lastY = 0;
      if (upX - fromX >= -4 && upX - fromX <= 4 && upY - fromY >= -4 && upY - fromY <= 4) gesture = 0;
      else if (upY > fromY) { if (upY - fromY > 4) gesture = 2; }
      else if (fromY - upY > 4) gesture = 1;
    }
    else {
      longPress = false;
      if (heldFrames >= 60) {
        cursor.x = upX;
        cursor.y = upY;
        gesture = 6;
        heldFrames = 0;
      }
    }
  }
}

// is the pen on the screen?
bool penDown(void)
{
  touchRead(&touch);
  return touch.px != 0 || touch.py != 0;
}

void waitFrame(void)
{

  swiWaitForVBlank();
  return;
}

void emptyC(void)
{

  return;
}

