#include "settings.h"
#include <stdio.h>
#include <string.h>

Settings settings;

static const char settingsFile[] = "/edicpop/edicpop.ini";

char *Settings::url(int slot)
{
  switch (slot) {
  case 0: return url0;
  case 1: return url1;
  case 2: return url2;
  default: return url3;
  }
}

void loadSettings()
{
  FILE *f = fopen(settingsFile, "rb");
  if (f) {
    fread(&settings, 1, sizeof settings, f);
    fclose(f);
  }
  if (settings.rate < 1 || settings.rate > 5) settings.rate = 5;
  if (settings.dictMode > 3) settings.dictMode = 0;
}

void saveSettings()
{
  FILE *f = fopen(settingsFile, "wb");
  if (f) {
    fwrite(&settings, 1, sizeof settings, f);
    fclose(f);
  }
}

void rememberPlace(const char *name, int pos)
{
  bool found = false;
  for (int i = 1; i < 20; i++)
    if (strcmp(settings.places[i].name, name) == 0) {
      settings.places[i].pos = pos;
      found = true;
    }
  if (!found) {
    int &newest = settings.places[0].pos;
    newest++;
    if (newest < 1 || newest > 19) newest = 1;
    strcpy(settings.places[newest].name, name);
    settings.places[newest].pos = pos;
  }
  saveSettings();
}

int placeOf(const char *name)
{
  int pos = 0;
  for (int i = 1; i < 20; i++)
    if (strcmp(settings.places[i].name, name) == 0) pos = settings.places[i].pos;
  return pos;
}
