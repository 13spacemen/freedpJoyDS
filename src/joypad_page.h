// The page that turns the DS into a controller for a PC.
#pragma once
#include "ask_box.h"
#include "icon_bar.h"
#include "key_pad.h"
#include "net.h"
#include "recorder.h"

class MainScreen;

// Where a stick is; 0, 0 is the middle.
struct Stick {
  int x = 0, y = 0;
  bool operator==(const Stick &s) const { return x == s.x && y == s.y; }
};

class JoypadPage : public Widget {
public:
  JoypadPage(u8 x0, u8 x1, u8 y0, u8 y1, MainScreen *owner);

  void show();
  void hide();
  void tick();               // once a frame, whether the page is shown or not
  bool isPlayingRecord() { return recorders[0]->isPlaying() || recorders[1]->isPlaying(); }

private:
  enum Swap { SwapNothing, SwapAll, SwapButtons };

  MainScreen *owner;
  IconBar *menu, *serverBar, *mouseBar, *cpadBar, *cstickBar;
  IconBar *recorderBars[2];
  Label *recorderTexts[2];
  Label *background, *serverText, *url;
  Label *log, *info, *status, *activity;     // on the top screen
  KeyPad *keys;
  AskBox *askBox;
  int askedRecorder = 0;

  Net *net;
  Recorder *recorders[2];
  int server = 0;            // 0..3 or Net::AllServers

  // the input
  int swap = SwapNothing;    // left and right hand
  bool mouseLeft = false, mouseRight = false;    // the mouse buttons on the screen
  u8 sentButtons[3] = {};
  Stick sentCpad, sentCstick, sentMouse;
  bool cpadMoved = false, cstickMoved = false;
  bool blink = false;

  void showControls();
  void showRecorders(bool v);
  void showSettings();
  void showWifi();
  void saveAndShowSettings();

  void chooseServer(int number);
  void connectServer();
  void disconnectServer();

  void handleQuestion();
  void handleMenu();
  void handleServerBar();
  void handleMouseBar();
  void handleCpadBar();
  void handleCstickBar();
  void handleRecorderBar(int i);

  bool isResendTime();
  void sendInput();
  void sendButtons(uint held);
  void sendCpad(uint held);
  void sendCstick(uint held);
  void sendMouse(uint held);
  void sendButtonPacket(const u8 *buttons);
  void sendStickPacket(char type, Stick stick, u8 flags = 0);
  void sendCpadPacket(Stick stick, u8 flags = 0);
  void sendCstickPacket(Stick stick);
  void sendMousePacket(Stick stick);
  void releaseAll(u8 cpadFlags = 0);
  void flash(u16 c);
};
