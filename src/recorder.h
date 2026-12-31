// Records the button packets in a file and plays them back.
#pragma once
#include <nds.h>
#include <stdio.h>
#include "label.h"
#include "net.h"

class Recorder {
public:
  Recorder(int number, Net *net, Label *label);

  void record();
  void stopRecording();
  void play();
  void stopPlaying();
  bool isRecording() { return recording; }
  bool isPlaying() { return playing; }

  void buttonsSent(const u8 *buttons);     // gives it the buttons to record
  void tick();                             // once a frame

private:
  static const int PacketSize = 3;         // START and SELECT with the cross (byte 3) are not recorded

  char path[0x20];
  Net *net;
  Label *label;              // "stop", "rec." or "play."
  FILE *file = 0;
  bool recording = false, playing = false;
  bool changed = false;      // there is a packet to record
  int frame = 0;
  int nextFrame = 0;         // when `packet` is to be played
  char packet[PacketSize];
  int dots = 0;

  bool readPacket();
  void showProgress(const char *what);
  void stop();
};
