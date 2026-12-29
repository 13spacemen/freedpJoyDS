// The joypad page: the DS as a controller for a PC.
#pragma once
#include <nds.h>
#include "globals.h"
#include "recorder.h"
#include "controls.h"
#include "network.h"
class JoypadPage : public Widget {
public:
    JoypadPage(u8 x0, u8 x1, u8 y0, u8 y1);
    IconBar *menu = 0;         // back, connect, disconnect, rate + and -, invert, circle pad to keys
    IconBar *mouse = 0;        // the mouse buttons, its speeds, START/SELECT keys
    IconBar *cpad = 0, *cstick = 0;
    IconBar *servers = 0;      // which server(s): 1 to 4, all
    IconBar *recBar[2] = {};   // record and play icons, one bar per recorder
    char unusedBytes1[8];
    Label *recText[2] = {};    // the recorders' state
    char unusedBytes2[8];
    u8 interval = 0;
    u8 recIcon = 0;            // 0 record, 1 play
    Label *slotText = 0;       // "i:p[1]"
    Label *url = 0;            // the server's address
    Label *networkStatus = 0;
    Label *info = 0;           // wifi status / ip / mac text
    Label *activity = 0;       // blinks on stick packets
    Label *unusedLabel;
    Label *log = 0;            // the settings as text
    u32 held = 0;              // keysHeld()
    KeyPad *keys = 0;          // the keyboard
    Widget *back = 0;          // the page before this one
    Net *net = 0;
    char *host = 0;            // parts of the address (Net::splitUrl)
    char unusedBytes3[4];
    char *scheme = 0;
    char *path = 0;
    char unusedBytes4[8];
    bool unusedA;
    int port = 0;
    int splitResult = 0;
    char unusedBytes5[4];
    char btnPkt[6] = {};       // 'a' + 4 button bytes (+ a zeroed sixth u8)
    char stickPkt[6] = {};     // 'b'/'c'/'d', flags, |x|, |y|, ?; [5] is zeroed
    u8 buttons[4] = {}, sent[4] = {};  // the button bytes now and in the last packet
    bool changed = false;
    bool blink = false;
    bool unusedB;
    bool left = false, right = false;  // the mouse buttons
    bool tapA = false, tapB = false, tapX = false, tapY = false;  // letters tapped on the screen
    char unusedBytes6;
    bool padUp = false, padDown = false, padLeft = false, padRight = false;  // the cross as circle pad
    bool keyY = false, keyX = false, keyB = false, keyA = false;  // the letters as c-stick or mouse
    bool crossAsPad = false;   // the cross is used as circle pad
    bool keyL = false, keyR = false;
    bool up = false, down = false, leftKey = false, rightKey = false;  // the keys as held
    char unusedBytes7;
    bool start = false, select = false;
    bool mouseWaits = false;   // "mouse [ suspend ]"
    AskBox *ask = 0;           // yes/no box
    u8 askSlot = 0;            // the recorder it asks about
    u8 interval2 = 0;
    Rec *rec[2] = {};
    char unusedBytes8[20];
    short extraButton = 0;     // 1 or 2: goes out as the fourth button u8
    char unusedBytes9[4];
    u8 stickMode = 0;          // 0 normal, 1/2 swapped (sticks negated)
    float accelX = 0, accelY = 0, accelZ = 0;  // only cleared
    float angleX = 0, angleY = 0, angleZ = 0;  // the motion sensor's
    u8 slot = 0;               // server slot (Net::send)
    bool unusedC, unusedD, unusedE, unusedF;  // only cleared

    // the intervals from the rate setting
    void applyRate();
    void showSettings();
    inline void showUrl();
    inline void showRecorders(bool v);   // the recorders' buttons and states
    void showControls();
    void setJoypadVisible(bool v);
    void handleRecorder(int k);

    // sends the circle pad
    void sendStick1(short x, short y, bool l, bool r);

    // sends the c-stick
    void sendStick2(short x, short y);

    // sends neutral input ('a' with no buttons, both sticks centred, 'd'), blinks
    // the activity label, and shows the wifi status with ip and mac
    void sendNeutral();
    void connectServer(const char *);
    void sendMouse(short x, short y, int left);
    void sendInput();
    void handleJoypad();
    inline void releaseButtons();
    inline void saveAndShow();
    inline void tapMouseBar(u8 speed);
    inline void useServer(int slot, char *name);
    inline void answerQuestion();
    void hide();
};
