// The joypad page: the DS as a controller for a PC.
#pragma once
#include <nds.h>
#include "globals.h"
#include "recorder.h"
#include "controls.h"
#include "network.h"
class JoypadPage : public Widget {
public:
    ROM_BODY JoypadPage(u8 x0, u8 x1, u8 y0, u8 y1);
    IconBar *menu;             // back, connect, disconnect, rate + and -, invert, circle pad to keys
    IconBar *mouse;            // the mouse buttons, its speeds, START/SELECT keys
    IconBar *cpad, *cstick;
    IconBar *servers;          // which server(s): 1 to 4, all
    IconBar *recBar[2];        // record and play icons, one bar per recorder
    char unusedBytes1[8];
    Label *recText[2];         // the recorders' state
    char unusedBytes2[8];
    u8 interval;
    u8 recIcon;                // 0 record, 1 play
    Label *slotText;           // "i:p[1]"
    Label *url;                // the server's address
    Label *networkStatus;
    Label *info;               // wifi status / ip / mac text
    Label *activity;           // blinks on stick packets
    Label *unusedLabel;
    Label *log;                // the settings as text
    u32 held;                  // keysHeld()
    KeyPad *keys;              // the keyboard
    Widget *back;              // the page before this one
    Net *net;
    char *host;                // parts of the address (Net::splitUrl)
    char unusedBytes3[4];
    char *scheme;
    char *path;
    char unusedBytes4[8];
    bool unusedA;
    int port;
    int splitResult;
    char unusedBytes5[4];
    char btnPkt[6];            // 'a' + 4 button bytes (+ a zeroed sixth u8)
    char stickPkt[6];          // 'b'/'c'/'d', flags, |x|, |y|, ?; [5] is zeroed
    u8 buttons[4], sent[4];    // the button bytes now and in the last packet
    bool changed;
    bool blink;
    bool unusedB;
    bool left, right;          // the mouse buttons
    bool tapA, tapB, tapX, tapY;  // letters tapped on the screen
    char unusedBytes6;
    bool padUp, padDown, padLeft, padRight;  // the cross as circle pad
    bool keyY, keyX, keyB, keyA;  // the letters as c-stick or mouse
    bool crossAsPad;           // the cross is used as circle pad
    bool keyL, keyR;
    bool up, down, leftKey, rightKey;  // the keys as held
    char unusedBytes7;
    bool start, select;
    bool mouseWaits;           // "mouse [ suspend ]"
    AskBox *ask;               // yes/no box
    u8 askSlot;                // the recorder it asks about
    u8 interval2;
    Rec *rec[2];
    char unusedBytes8[20];
    short extraButton;         // 1 or 2: goes out as the fourth button u8
    char unusedBytes9[4];
    u8 stickMode;              // 0 normal, 1/2 swapped (sticks negated)
    float accelX, accelY, accelZ;  // only cleared
    float angleX, angleY, angleZ;  // the motion sensor's
    u8 slot;                   // server slot (Net::send)
    bool unusedC, unusedD, unusedE, unusedF;  // only cleared

    // the intervals from the rate setting
    __attribute__((noinline)) void applyRate();
    void showSettings();
    NO_BODY inline void showUrl();
    inline void showRecorders(bool v);   // the recorders' buttons and states
    __attribute__((noinline)) void showControls();
    __attribute__((noinline, noclone)) void setJoypadVisible(bool v);
    __attribute__((noinline)) void handleRecorder(int k);

    // sends the circle pad
    __attribute__((noinline)) void sendStick1(short x, short y, bool l, bool r);

    // sends the c-stick
    __attribute__((noinline)) void sendStick2(short x, short y);

    // sends neutral input ('a' with no buttons, both sticks centred, 'd'), blinks
    // the activity label, and shows the wifi status with ip and mac
    __attribute__((noinline)) void sendNeutral();
    __attribute__((noinline)) void connectServer(const char *);
    __attribute__((noinline)) void sendMouse(short x, short y, int left);
    __attribute__((noinline)) void sendInput();
    void handleJoypad();
    inline void releaseButtons();
    inline void saveAndShow();
    inline void tapMouseBar(u8 speed);
    __attribute__((always_inline)) inline void useServer(int slot, char *name);
    __attribute__((always_inline)) inline void answerQuestion();
    void hide();
};
