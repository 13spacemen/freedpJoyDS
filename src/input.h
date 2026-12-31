// The pen on the touch screen.
#pragma once
#include <nds.h>

enum Gesture {
  NoGesture = -1,
  Tap,
  SwipeUp,
  SwipeDown,
  LongPress = 4,             // the pen is down for a second
  Hold,                      // and is still down
  LongPressEnd
};
extern Gesture gesture;      // what the pen did in this frame; NoGesture once a widget has used it

extern bool penDown;
extern int heldFrames;       // how long the pen is down
extern int penX, penY;       // where it is, in pixels; where it came down for a tap or a swipe

// The pen in the widget that asked last (Widget::locatePen), in characters; -1 if it is outside the screen.
extern int tileX, tileY;

extern u8 frames;            // counts the frames, 0..120

void readGesture();
bool screenTouched();        // reads the touch screen now, for loops that take long
