// The dictionaries, in StarDict format, and looking words up in them.
#pragma once
#include <nds.h>
#include <sys/types.h>
#include <stdio.h>
#include <zlib.h>
#include "string_list.h"

class Label;

// A dictionary: the words with the places of their texts in memory, the texts on the card.
struct Lexicon {
  const char *entries = 0;   // for each word: the word, a 0, the place and the length of its text
  int *starts = 0;           // where the entries begin
  int count = 0;
  FILE *texts = 0;
  gzFile zipped = 0;         // the texts, if they are only there gzipped
  int size = 0;              // of the texts

  bool isInstalled() const { return entries != 0; }
};

class Dictionary {
public:
  // which dictionaries are used
  enum Mode { All, LexitronOnly, WordnetOnly, CideOnly };
  int mode = All;

  char key[0x81] = {};       // the word that was found
  bool found = false;
  bool exact = false;        // `key` is the word that was asked for, not the beginning of it
  StringList list;           // what listWords and splitText found
  char log[0x201] = {};      // what was found at the start

  virtual void openAll();

  void nextMode() { mode = mode < CideOnly ? mode + 1 : All; }
  void previousMode() { mode = mode > All ? mode - 1 : CideOnly; }

  // Look a word up and return its text; the text's colours go to `label`. With `longest` the word is the
  // longest one that `word` begins with. translate() goes by the first letter.
  const char *translate(Label *label, const char *word, bool longest = false);
  const char *translateEnglish(Label *label, const char *word, bool longest = false);
  const char *translateThai(Label *label, const char *word, bool longest = false);

  // The words that begin with a prefix, a line each.
  const char *listWords(const char *prefix, bool thai);
  // Lists the words found from each letter of a text on.
  void splitText(const char *text);
  // Is there a word with a sound at the beginning of a text of this length? It is in `key` then.
  bool findSpokenWord(const char *text, int length);

protected:
  Lexicon lexitron, lexitronThai, wordnet, cide;
  Lexicon englishSounds, thaiSounds;

  void openIndex(Lexicon &lex, const char *name, uint size, int count);
  void openTexts(Lexicon &lex, const char *name);
  void openZipped(Lexicon &lex, const char *name);
  void writeLog(const char *s);
  void logCredits();

private:
  static const uint TextSize = 0x800;

  struct { char word[0x81]; u32 pos, length; } entry = {};   // the one read last
  bool stem = false;         // try a word without its ending too
  Label *label = 0;
  char raw[TextSize + 1] = {}, text[TextSize + 1] = {}, page[TextSize + 1] = {};

  void readEntry(const Lexicon &lex, int i, int length = 0);
  int compareEntry(const Lexicon &lex, int i, const char *word, int length = 0);
  int search(const Lexicon &lex, const char *word, int length = 0);
  int searchFirst(const Lexicon &lex, const char *prefix, int length);
  int findWord(const Lexicon &lex, const char *word);
  int findLongest(const Lexicon &lex, const char *text);
  void listFrom(const Lexicon &lex, const char *prefix);

  void begin(Label *label, const char *word);
  void lookUp(const Lexicon &lex, bool longest);
  void readText(const Lexicon &lex);
  void addTitle(const char *title);
  void addText(const char *s);
  void addMark(int from, int to);
  void markWordClasses(const char *s);
  void markSenses(const char *s);
  void markNumbers(const char *s);
};

// The DS has room for one dictionary only, LEXiTRON English-Thai.
class DsDictionary : public Dictionary {
public:
  void openAll() override;
};

extern Dictionary *dictionary;
