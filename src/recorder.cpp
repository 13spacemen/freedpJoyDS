#include "recorder.h"
#include <string.h>

static const u16 Green = 0x3e0, Red = 0x1f;

Recorder::Recorder(int number, Net *net, Label *label) : net(net), label(label)
{
  sprintf(path, "/edicpop/record%d.dat", number);
}

// closes the file, whether it was recorded or played
void Recorder::stop()
{
  recording = playing = false;
  if (file) fclose(file);
  file = 0;
  label->color = White;
  label->putText("stop");
  label->draw();
}

void Recorder::record()
{
  if (recording || playing) return;
  file = fopen(path, "wb");
  if (!file) return;
  recording = true;
  frame = 0;
  label->color = Red;
}

void Recorder::stopRecording()
{
  if (recording) stop();
}

void Recorder::play()
{
  if (playing || recording) return;
  file = fopen(path, "rb");
  if (!file) return;
  frame = 0;
  label->color = Green;
  playing = readPacket();
  if (!playing) {
    fclose(file);
    file = 0;
  }
}

void Recorder::stopPlaying()
{
  if (playing) stop();
}

void Recorder::buttonsSent(const u8 *buttons)
{
  changed = true;
  if (playing) return;
  packet[0] = 'a';
  packet[1] = buttons[0];
  packet[2] = buttons[1];
}

bool Recorder::readPacket()
{
  return fread(&nextFrame, sizeof nextFrame, 1, file) == 1 && fread(packet, PacketSize, 1, file) == 1;
}

// "rec.", "rec..", "rec..."
void Recorder::showProgress(const char *what)
{
  char s[10];
  sprintf(s, "%s%.*s", what, dots + 1, "...");
  dots = (dots + 1) % 3;
  label->putText(s);
  label->draw();
}

void Recorder::tick()
{
  if (recording && changed) {
    showProgress("rec");
    fwrite(&frame, sizeof frame, 1, file);
    fwrite(packet, PacketSize, 1, file);
    changed = false;
  }
  if (playing && frame == nextFrame) {
    if (net->connected[0]) {
      net->send(packet, PacketSize, 0);
      showProgress("play");
    }
    if (!readPacket()) {     // and again from the beginning
      rewind(file);
      if (!readPacket()) stop();
      frame = -1;
    }
  }
  frame++;
}
