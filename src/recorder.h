// Input recorder ("rec." / "stop" label), locally to a file or remotely via the server.
#pragma once
#include <stdio.h>
#include "network.h"
#include "controls.h"
#include "globals.h"
class Rec {
public:
    const char *name;
    char *input = 0;           // current 3-u8 input packet
    int frame = 0;             // frame counter
    bool changed = false;      // input changed since last record write
    bool unusedFlag;
    char file[0x2e - 0x0e];    // the recording's file name
    char cmd[4] = {};          // TCP command to the server
    int unusedInt;
    int nextFrame = 0;         // frame of the next recorded packet
    int dots = 0;              // "rec." / "rec.." / "rec..." animation step
    FILE *fp = 0;
    Net *net = 0;
    Label *activity = 0;
    Label *label = 0;
    char unusedBytes1;
    bool remote = false;
    char unusedBytes2[10];
    u8 unusedCount;
    char unusedBytes3[3];
    bool recording = false;
    bool playing = false;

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
        label->putText(s);
        label->draw();
    }

    void closeFile()
    {
        if (fp) fclose(fp);
        fp = 0;
    }

    // the local half of stopPlay: close the file, show "stop", clear this player's flag.
    void stopFile();

    inline void play();
    inline void record();

    inline void stopRecord();

    void stopPlay();

    // once a frame: writes changed input, or replays recorded input
    void tick();
};
