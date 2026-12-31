#include "voice.h"
#include <ctype.h>
#include <nds.h>
#include <stdio.h>
#include <string.h>
#include "ivorbisfile.h"
#include "nitrofs.h"
#include "text.h"

// The sounds are in several files, each with a nitro file system: a folder for each part of the alphabet.
// A word is in the first one that it doesn't come after.
struct SoundFolder {
  char letter;               // the word's first letter
  const char *next;          // and its next ones
  const char *name;
};
static const SoundFolder englishFolders[] = {
  {'a', "m", "am"}, {'a', "z", "az"},
  {'b', "i", "bi"}, {'b', "z", "bz"},
  {'c', "l", "cl"}, {'c', "z", "cz"},
  {'d', "ir", "dir"}, {'d', "", "dzz"},
  {'e', "", "e"}, {'f', "", "f"}, {'g', "", "g"}, {'h', "", "h"}, {'i', "", "i"},
  {'k', "", "j_k"}, {'l', "", "l"},
  {'m', "h", "mh"}, {'m', "z", "mz"},
  {'n', "", "n"}, {'o', "", "o"},
  {'p', "n", "pn"}, {'p', "z", "pz"},
  {'q', "", "q"},
  {'r', "ep", "rep"}, {'r', "", "rzz"},
  {'s', "ez", "sez"}, {'s', "om", "som"}, {'s', "ti", "sti"}, {'s', "", "szz"},
  {'t', "i", "ti"}, {'t', "z", "tz"},
  {'u', "", "u"}, {'v', "", "v"}, {'w', "", "w"}, {'z', "", "x_z"}
};
// The Thai files have numbers; the folder in them is named after its first and last letter.
static const SoundFolder thaiFolders[] = {
  {'\241', "", "\241"}, {'\244', "", "\242_\244"}, {'\255', "", "\245_\255"}, {'\265', "", "\256_\265"},
  {'\271', "", "\266_\271"}, {'\274', "", "\272_\274"}, {'\301', "", "\275_\301"}, {'\306', "", "\302_\306"},
  {'\312', "", "\307_\312"}, {'\315', "", "\313_\315"}, {'\340', "", "\316_"}
};

// Opens the file with a word's sound, 0 if there is none.
static FILE *openSound(const char *word)
{
  if (!*word) return 0;
  bool thai = startsThai(word);
  const SoundFolder *folders = thai ? thaiFolders : englishFolders;
  int count = thai ? sizeof thaiFolders / sizeof *thaiFolders : sizeof englishFolders / sizeof *englishFolders;
  for (int i = 0; i < count; i++) {
    const SoundFolder &f = folders[i];
    if ((u8)*word > (u8)f.letter || strncmp(word + 1, f.next, strlen(f.next)) > 0) continue;
    char path[0x100];
    if (thai) sprintf(path, "/edicpop/sound/LexThaiOGG_%d", i + 1);
    else sprintf(path, "/edicpop/sound/LexEnglishOGG_%s", f.name);
    if (!nitroFSInit(path)) return 0;
    snprintf(path, sizeof path, "nitro:/edicpop/sound/%s%s/%s.ogg", thai ? "" : "LexEnglishOGG_", f.name, word);
    return fopen(path, "rb");
  }
  return 0;
}

static const int BuffersPerSecond = 4;
static const int MaxBuffer = 0x2000;
alignas(32) static char playing[MaxBuffer];

static volatile bool bufferPlayed;
static void bufferEnds() { bufferPlayed = true; }

static void playBuffer(int size, int rate)
{
  DC_FlushRange(playing, size);
  int channel = soundPlaySample(playing, SoundFormat_16Bit, size, rate, 0x7f, 0x40, false, 0);
  bufferPlayed = false;
  timerStart(0, ClockDivider_1024, -0x7fd8 / BuffersPerSecond, bufferEnds);
  while (!bufferPlayed) swiWaitForVBlank();
  soundKill(channel);
}

void playWord(char *word)
{
  for (char *c = word; *c; c++) *c = tolower(*c);
  bool thai = startsThai(word);
  int rate = thai ? 8000 : 16000;
  int size = thai ? MaxBuffer / 2 : MaxBuffer;

  FILE *f = openSound(word);
  if (!f) {
    puts("file not found");
    return;
  }
  OggVorbis_File ogg;
  if (ov_open(f, &ogg, 0, 0) < 0) {
    puts("Input does not appear to be an Ogg bitstream.");
    fclose(f);
    return;
  }

  soundEnable();
  int filled = 0, got, section;
  do {
    got = ov_read(&ogg, playing + filled, size - filled, &section);
    if (got > 0) filled += got;
    if (filled == size || got <= 0) {
      memset(playing + filled, 0, size - filled);
      playBuffer(size, rate);
      filled = 0;
    }
  } while (got > 0);
  timerStop(0);
  soundDisable();
  ov_clear(&ogg);            // closes the file too
}
