// Input recorder ("rec." / "stop" label), locally to a file or remotely via the server.
#pragma once
#include <stdio.h>
#include "network.h"
#include "controls.h"
#include "globals.h"
class Rec {
public:
    const char *name;
    char *input;               // current 3-u8 input packet
    int frame;                 // frame counter
    bool changed;              // input changed since last record write
    bool unusedFlag;
    char file[0x2e - 0x0e];    // the recording's file name
    char cmd[4];               // TCP command to the server
    int unusedInt;
    int nextFrame;             // frame of the next recorded packet
    int dots;                  // "rec." / "rec.." / "rec..." animation step
    FILE *fp;
    Net *net;
    Label *activity;
    Label *label;
    char unusedBytes1;
    bool remote;
    char unusedBytes2[10];
    u8 unusedCount;
    char unusedBytes3[3];
    bool recording;
    bool playing;

    Rec(const char *name, Net *net, Label *activity, Label *label)
    {
      this->name = name;
      frame = 0;
      dots = 0;
      unusedFlag = false;
      changed = false;
      unusedCount = 10;
      this->net = net;
      this->activity = activity;
      this->label = label;
      file[0] = 0;
      strcat(file, "/edicpop");
      strcat(file, "/record");
      strcat(file, this->name);
      strcat(file, ".dat");
    }

    void show(const char *s)
    {
        label->putText_ool(s);
        label->draw();
    }

    // the local half of stopPlay: close the file, show "stop", clear this player's flag.
    void stopFile();

    inline void play();
    inline void record();

    inline void stopRecord();
    __attribute__((noinline)) void stopRecord_ool();   // the same, called

    __attribute__((noinline)) void stopPlay();

    // once a frame: writes changed input, or replays recorded input
    __attribute__((noinline)) void tick();
};
