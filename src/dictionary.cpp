#include "dictionary.h"
#include <algorithm>
#include <ctype.h>
#include <string.h>
#include <strings.h>
#include "label.h"
#include "text.h"

Dictionary *dictionary;

// ---- opening ----

void Dictionary::writeLog(const char *s)
{
  appendText(log, 0x200, s);
}

static void filePath(char *path, const char *name)
{
  snprintf(path, 0x100, "/edicpop/%s", name);
}

// The program knows how large the index is and how many words it has.
void Dictionary::openIndex(Lexicon &lex, const char *name, uint size, int count)
{
  char path[0x100];
  filePath(path, name);
  FILE *f = fopen(path, "rb");
  if (!f) {
    writeLog("\n [X]");
    return;
  }
  char *entries = newText(size);
  int *starts = new int[count]();
  fread(entries, 1, size, f);
  fclose(f);

  int n = 0;
  for (uint i = 0; i < size && n < count; i++)
    if (entries[i] == 0) {
      i += 8;                // the place and the length of the text
      n++;
      if (n < count) starts[n] = i + 1;
    }
  lex.entries = entries;
  lex.starts = starts;
  lex.count = count;

  char line[0x100];
  snprintf(line, sizeof line, "\n%.*s\n   idx [/] %dwords (%db)", (int)strlen(name) - 4, name, n, starts[count - 1]);
  writeLog(line);
}

void Dictionary::openTexts(Lexicon &lex, const char *name)
{
  char path[0x100];
  filePath(path, name);
  lex.texts = fopen(path, "rb");
  if (lex.texts) {
    fseek(lex.texts, 0, SEEK_END);
    lex.size = ftell(lex.texts);
  }
  writeLog(lex.texts ? "\n   dict [/]" : "\n   dict [X]");
}

void Dictionary::openZipped(Lexicon &lex, const char *name)
{
  char path[0x100];
  filePath(path, name);
  lex.zipped = gzopen(path, "rb");
  writeLog(lex.zipped ? "  dict.dz [/]" : "  dict.dz [X]");
}

void Dictionary::logCredits()
{
  writeLog("\nThis word list is created by the adaptation of LEXiTRON? developed by NECTEC http://www.nectec.or.th\n");
}

void Dictionary::openAll()
{
  writeLog("/edicpop/");
  writeLog("\n=========== words ============");
  openIndex(lexitron, "lexitron-et-2.0.idx", 0xEE7ED, 0xCF13);
  openTexts(lexitron, "lexitron-et-2.0.dict");
  openIndex(lexitronThai, "lexitron-te-2.0.idx", 0x103058, 0x7E6C);
  openTexts(lexitronThai, "lexitron-te-2.0.dict");
  openIndex(wordnet, "dictd_www.dict.org_wn.idx", 0x2E6F15, 0x2481F);
  openTexts(wordnet, "dictd_www.dict.org_wn.dict");
  if (!wordnet.texts) openZipped(wordnet, "dictd_www.dict.org_wn.dict.dz");
  openIndex(cide, "dictd_www.dict.org_gcide.idx", 0x329CD6, 0x2A88E);
  openTexts(cide, "dictd_www.dict.org_gcide.dict");
  if (!cide.texts) openZipped(cide, "dictd_www.dict.org_gcide.dict.dz");
  writeLog("\n========== sounds ============");
  openIndex(thaiSounds, "LexThaiMP3.idx", 0xE87B0, 0x7075);
  openTexts(thaiSounds, "LexThaiMP3.dat");
  openIndex(englishSounds, "LexEnglishMP3.idx", 0xED859, 0xCE35);
  openTexts(englishSounds, "LexEnglishMP3.dat");
  writeLog("\n==============================");
  logCredits();
}

void DsDictionary::openAll()
{
  writeLog("/edicpop/");
  writeLog("\ncan only use lexitron-et !!!");
  writeLog("\n=========== words ============");
  openIndex(lexitron, "lexitron-et-2.0.idx", 0xEE7ED, 0xCF13);
  openTexts(lexitron, "lexitron-et-2.0.dict");
  logCredits();
}

// ---- the index ----

// Copies a text of `length` bytes and turns its Thai letters from UTF-8 (E0 B8 xx, E0 B9 xx) into TIS-620.
static void copyThai(char *to, uint size, const char *from, uint length)
{
  uint n = 0;
  for (uint i = 0; i < length && n < size; i++) {
    u8 c = from[i];
    if (c == 0xe0 && i + 2 < length) {
      c = from[i + 2] + (from[i + 1] == 0xb8 ? 0x20 : 0x60);
      i += 2;
    }
    to[n++] = c;
  }
  to[n] = 0;
}

static u32 bigEndian(const u8 *p)
{
  return p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3];
}

// Reads a word of the index and where its text is; with `length` only so many letters of the word.
void Dictionary::readEntry(const Lexicon &lex, int i, int length)
{
  const char *s = lex.entries + lex.starts[i];
  int n = strlen(s);
  copyThai(entry.word, 0x80, s, n);
  if (length) {
    if (length < 0x80) entry.word[length] = 0;
    return;
  }
  const u8 *numbers = (const u8 *)s + n + 1;
  entry.pos = bigEndian(numbers);
  entry.length = bigEndian(numbers + 4);
}

int Dictionary::compareEntry(const Lexicon &lex, int i, const char *word, int length)
{
  readEntry(lex, i, length);
  return strcasecmp(entry.word, word);
}

// Finds a word, or with `length` one that begins with it. Returns its number, -1 if there is none.
int Dictionary::search(const Lexicon &lex, const char *word, int length)
{
  int low = 0, high = lex.count;
  while (low <= high) {
    int middle = (low + high) / 2;
    int order = middle < lex.count ? compareEntry(lex, middle, word, length) : 1;
    if (order == 0) return middle;
    if (order < 0) low = middle + 1;
    else high = middle - 1;
  }
  return -1;
}

int Dictionary::searchFirst(const Lexicon &lex, const char *prefix, int length)
{
  int i = search(lex, prefix, length);
  while (i > 0 && compareEntry(lex, i - 1, prefix, length) == 0) i--;
  return i;
}

static bool endsWith(const char *word, const char *ending)
{
  int start = strlen(word) - strlen(ending);
  return start >= 0 && strcasecmp(word + start, ending) == 0;
}

// Finds a word, or if `stem` is set the word without its English ending, and copies it to `key`.
int Dictionary::findWord(const Lexicon &lex, const char *word)
{
  static const struct { const char *ending, *replacement; } endings[] = {
    {"s", ""}, {".", ""}, {"!", ""}, {"d", ""}, {"es", ""}, {"er", ""}, {"or", ""}, {"ed", ""},
    {"ies", "y"}, {"ied", "y"}, {"ing", ""}, {"ing", "e"}, {"ion", ""}, {"ion", "e"}
  };
  int i = search(lex, word);
  if (i < 0 && stem)
    for (const auto &e : endings)
      if (endsWith(word, e.ending)) {
        char shorter[0x81];
        strcpy(shorter, word);
        strcpy(shorter + strlen(word) - strlen(e.ending), e.replacement);
        i = search(lex, shorter);
        if (i >= 0) break;
      }
  if (i >= 0) strcpy(key, entry.word);
  return i;
}

// Finds the longest word that a text begins with, and copies it to `key`.
int Dictionary::findLongest(const Lexicon &lex, const char *text)
{
  char start[0x81];
  int textLength = std::min((int)strlen(text), 0x80);
  strncpy(start, text, 1);
  start[1] = 0;
  int i = searchFirst(lex, start, 1);
  if (i < 0) return -1;

  // one letter more each time, as long as there are words that begin so
  int longest = -1;
  int length = 1;
  while (length <= textLength && i < lex.count) {
    memcpy(start, text, length);
    start[length] = 0;
    int order = compareEntry(lex, i, start, length);
    if (order > 0) break;
    if (order < 0) i++;
    else {
      readEntry(lex, i);
      if (entry.word[length] == 0) longest = i;
      length++;
    }
  }
  if (longest >= 0) {
    readEntry(lex, longest);
    strcpy(key, entry.word);
  }
  return longest;
}

// ---- lists of words ----

void Dictionary::listFrom(const Lexicon &lex, const char *prefix)
{
  int length = strlen(prefix);
  int i = searchFirst(lex, prefix, length);
  if (i < 0) return;
  readEntry(lex, i, length);
  strcpy(key, entry.word);

  // the word after the last match is listed too
  for (bool matches = true; matches && i < lex.count; i++) {
    readEntry(lex, i);
    list.add(entry.word);
    matches = strncasecmp(entry.word, prefix, length) == 0;
  }
}

const char *Dictionary::listWords(const char *prefix, bool thai)
{
  list.clear();
  if (thai) {
    if (lexitronThai.isInstalled()) listFrom(lexitronThai, prefix);
  }
  else {
    if ((mode == All || mode == LexitronOnly) && lexitron.isInstalled()) listFrom(lexitron, prefix);
    if ((mode == All || mode == WordnetOnly) && wordnet.isInstalled()) listFrom(wordnet, prefix);
    if ((mode == All || mode == CideOnly) && cide.isInstalled()) listFrom(cide, prefix);
  }
  return list.store.text;
}

void Dictionary::splitText(const char *text)
{
  list.clear();
  for (const char *s = text; *s; s++) {
    if (startsThai(s)) {
      if (lexitronThai.isInstalled() && findLongest(lexitronThai, s) >= 0) list.add(key);
      continue;
    }
    if ((mode == All || mode == LexitronOnly) && lexitron.isInstalled() && findLongest(lexitron, s) >= 0) list.add(key);
    if ((mode == All || mode == WordnetOnly) && wordnet.isInstalled() && findLongest(wordnet, s) >= 0) list.add(key);
    if ((mode == All || mode == CideOnly) && cide.isInstalled() && findLongest(cide, s) >= 0) list.add(key);
  }
}

bool Dictionary::findSpokenWord(const char *text, int length)
{
  char start[0x100];
  snprintf(start, sizeof start, "%.*s", std::max(length, 0), text);
  const Lexicon &sounds = startsThai(start) ? thaiSounds : englishSounds;
  const Lexicon &words = startsThai(start) ? lexitronThai : lexitron;
  if (sounds.isInstalled()) return findLongest(sounds, start) >= 0;
  return words.isInstalled() && findLongest(words, start) >= 0;
}

// ---- translating ----

const char *Dictionary::translate(Label *label, const char *word, bool longest)
{
  return startsThai(word) ? translateThai(label, word, longest) : translateEnglish(label, word, longest);
}

void Dictionary::begin(Label *label, const char *word)
{
  this->label = label;
  label->clearStyles();
  copyString(key, 0x80, word);
  found = false;
  *page = 0;
}

const char *Dictionary::translateEnglish(Label *label, const char *word, bool longest)
{
  begin(label, word);
  exact = false;
  stem = true;
  if (mode == All || mode == LexitronOnly) {
    if (lexitron.isInstalled()) {
      lookUp(lexitron, longest);
      addTitle(mode == All ? "<-cide=====All==========lexi->\n" : "<-all======LEXITRON====wordn->\n");
      markWordClasses(text);
      addText(text);
      addText("\n\n");
    }
    else addText("lexitron not installed\n");
  }
  if (mode == All || mode == WordnetOnly) {
    if (wordnet.isInstalled()) {
      lookUp(wordnet, longest);
      addTitle(mode == All ? "===========WORDNET============\n" : "<-lex======WORDNET======cide->\n");
      markSenses(text);
      addText(text);
      addText("\n\n");
    }
    else addText("===========WORDNET============\nWORDNET not installed\n");
  }
  if (mode == All || mode == CideOnly) {
    if (cide.isInstalled()) {
      lookUp(cide, longest);
      addTitle(mode == All ? "===========CIDE===============\n" : "<-wordn====CIDE==========all->\n");
      markNumbers(text);
      addText(text);
    }
    else addText("===========CIDE===============\nCIDE not installed\n");
  }
  return page;
}

const char *Dictionary::translateThai(Label *label, const char *word, bool longest)
{
  begin(label, word);
  stem = false;
  if (lexitronThai.isInstalled()) {
    exact = false;
    lookUp(lexitronThai, longest);
    markWordClasses(text);
    addText(text);
  }
  else addText("lexitron not installed\n");
  return page;
}

// Looks `key` up; `text` is then what the dictionary has about it.
void Dictionary::lookUp(const Lexicon &lex, bool longest)
{
  *text = 0;
  int i = longest ? findLongest(lex, key) : findWord(lex, key);
  if (!longest) exact = true;
  if (i >= 0) {
    found = true;
    stem = false;            // the other dictionaries look for the word that was found
    readText(lex);
  }
  else strcpy(text, "meaning not found");
}

void Dictionary::readText(const Lexicon &lex)
{
  uint length = std::min(entry.length, (u32)TextSize);
  if (lex.texts) {
    if ((int)entry.pos > lex.size) {
      strcpy(text, "dictionary size is incorrect");
      return;
    }
    fseek(lex.texts, entry.pos, SEEK_SET);
    length = fread(raw, 1, length, lex.texts);
    copyThai(text, TextSize, raw, length);
  }
  else if (lex.zipped) {
    gzseek(lex.zipped, entry.pos, SEEK_SET);
    int n = gzread(lex.zipped, text, length);
    text[std::max(n, 0)] = 0;
  }
}

void Dictionary::addText(const char *s)
{
  appendText(page, TextSize, s);
}

// ---- colours ----

static const u16 MarkColor = 0x7ce0;

void Dictionary::addTitle(const char *title)
{
  int from = strlen(page);
  addText(title);
  label->addStyle(from, strlen(page) - 1, MarkColor, FieldColor, false);
}

// Marks characters of the text that is added to the page next.
void Dictionary::addMark(int from, int to)
{
  int start = strlen(page);
  label->addStyle(start + from, start + to, MarkColor, FieldColor, true);
}

// The length of a word class at the beginning of a text without its point, 0 if there is none.
static int wordClassLength(const char *s)
{
  static const char *const classes[] = {
    "N.", "V.", "VT.", "VI.", "SL.", "ADJ.", "ADV.", "AUX.", "INT.", "SUF.", "IDM.", "END.", "PRF.", "ART.",
    "PRON.", "CONJ.", "PREP.", "ABBR.", "CLAS.", "PHRV."
  };
  for (const char *c : classes)
    if (strncmp(s, c, strlen(c)) == 0) return strlen(c) - 1;
  return 0;
}

void Dictionary::markWordClasses(const char *s)
{
  for (int i = 0; s[i]; ) {
    int length = wordClassLength(s + i);
    if (length) {
      addMark(i, i + length);
      i += length;
    }
    else i++;
  }
}

// "noun 1: .. 2: .. 10: ..", the 1 together with the word before it
void Dictionary::markSenses(const char *s)
{
  for (int i = 0; s[i]; i++) {
    if (!isdigit(s[i])) continue;
    if (s[i + 1] == ':') {
      int from = i;
      if (s[i] == '1') {
        from -= 2;
        while (from >= 0 && s[from] != ' ') from--;
        from++;
      }
      addMark(from, i + 1);
    }
    else if (isdigit(s[i + 1]) && s[i + 2] == ':') {
      addMark(i, i + 1);
      i++;
    }
  }
}

// "1. .. 2. .. 10. .."
void Dictionary::markNumbers(const char *s)
{
  for (int i = 0; s[i]; i++) {
    if (!isdigit(s[i])) continue;
    if (s[i + 1] == '.') addMark(i, i + 1);
    else if (isdigit(s[i + 1]) && s[i + 2] == '.') {
      addMark(i, i + 1);
      i++;
    }
  }
}
