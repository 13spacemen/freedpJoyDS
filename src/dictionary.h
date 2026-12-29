#pragma once
#include "widget.h"
#include "string_list.h"

struct DictEntry { char *word; u32 pos, len; };   // an index entry: the word, then where its text is

// The dictionaries and what is looked up in them. The arrays go by dictionary: LEXiTRON English-Thai, LEXiTRON Thai-English, CIDE, WordNet,
// and the words that can be spoken, Thai and English.
class Dictionary {
public:
    Dictionary()
    {
      lexitronIndex = 0; thaiIndex = 0; cideIndex = 0; wordnetIndex = 0; englishSoundIndex = 0; thaiSoundIndex = 0;
      lexitron = 0; thai = 0; cide = 0; wordnet = 0; thaiSounds = 0; englishSounds = 0;
      out = 0;
      entry.word = new char[0x80];
      list = new StringList;
      cap = 0x800;
      html = new char[0x1000];
      mode = 0;
      line = new char[0x100];
      log = new char[0x200];
      *log = 0;
      text = new char[cap];
      raw = new char[cap];
      key = new char[0x80];
      joined = new char[cap];
      *text = 0;
      found = false;
      fg = 0x7ce0;
      bg = 0x77bd;
    }
    __attribute__((noinline)) void loadIndex(const char *name, FILE **pf, uint size, int **pstarts, char **pbuf, uint n);
    __attribute__((noinline)) void openDictionary(const char *name, FILE **f, int *size);
    virtual void openAll();
    FILE *lexitronIndex, *thaiIndex, *cideIndex, *wordnetIndex, *thaiSoundIndex, *englishSoundIndex;  // the open index files, 0 if not there
    FILE *lexitron, *thai, *cide, *wordnet, *thaiSounds, *englishSounds;  // the texts
    gzFile cideZ, wordnetZ;    // or gzipped
    StringList *list;          // the words found
    char unusedBytes1[4];
    u32 got;                   // bytes read by readMeaning
    int lexitronSize, thaiSize, wordnetSize, cideSize, thaiSoundsSize, englishSoundsSize;
    DictEntry entry;           // the one read last
    char *names[6];            // the index files' contents
    int *index[6];             // and where each entry starts in them
    char *line;                // 0x100 bytes: a path, a title, the text to look up
    char *raw;                 // a meaning as the file has it
    u32 cap;                   // size of the text buffers
    char *key;                 // the word looked up
    char *joined;
    char *text;
    char *html;
    short mode;                // 0: all dictionaries, 1..3: one of them
    uint count;                // words of the index read last
    bool stem;                 // look for the word without its ending too: until one dictionary has it
    class Label *out;          // the label the translation is for: its style ranges are filled
    short from, to;            // the header line in html
    u16 fg, bg;                // colours of the word classes (N. VT. ..)
    char *log;                 // what was found at the start, shown on the top screen
    bool found;
    bool exact;                // false: the key is shown after a "~"
    NO_BODY inline void logCredits();
    inline void readIndex(FILE *&f, char *&buf, uint size, int *&starts, uint n);
    inline void logNumber(const char *format, int n);
    inline void openZipped(const char *name, gzFile *f);
    inline void headLine2(char *all, char *one);
    inline void headLine(char *all, char *one);
    inline void unzipMeaning(void *&z);
    __attribute__((always_inline)) inline void colourWordClasses(char *m, int length);
    __attribute__((always_inline)) inline void colourSenses(char *s);
    inline void colourNumbers(char *s);
    __attribute__((noclone)) inline void lookLexitron(int longest);  // part of translateEnglish
    inline void readLexitron(int res);
    __attribute__((noinline)) void readEntry(int start, u16 len, char *buf);
    __attribute__((noinline)) void listWords(char *prefix_, int *index, char *buf, int count);
    __attribute__((noinline)) int longestWord(char *key, int *index_, char *buf, uint count_, const char *);
    __attribute__((noinline)) void splitText(char *s, bool everyLetter);
    __attribute__((noinline)) int findWord(char *key, int *index, char *buf, int count, char stem_);
    inline void readMeaning(DictEntry *where, FILE *file, int fileSize);
    __attribute__((noinline, noclone)) void readMeaning_ool(DictEntry *where, FILE *file, int fileSize);   // the same, called
    __attribute__((noinline)) int wordClassLength(char *s, u16 p);
    char *translateEnglish(char *word, int longest);
    __attribute__((noinline)) char *translateWord(Label *label, char *word, int longest);
    inline int firstEntry(char *key, int *index, char *buf, int pos);
    inline bool addEntry(int pos, char *buf);
    inline int searchEntry(char *key, int *index, char *buf, int count);
    inline void addEntriesFrom(char *key, int *index, char *buf, int count, int j);
    inline int addFoundKey(int len);
    inline char *englishInto(Label *l, char *s);
    inline void previousDictionary();
    inline void nextDictionary();
    inline char *thaiInto(Label *l, char *s);
    inline char *wordsLike(char *s);
    inline bool addListed(int pos, char *buf);
    inline void listFrom(char *key, int *index, char *buf, int count, int j);
    inline int searchListed(char *key, int *index, char *buf, int count);
    inline void findListed(char *key, int *index, char *buf, int count);
    inline char *thaiWordsLike(char *s);
    inline int findThai(char *key, int *index, char *buf, int count, bool stem);
    __attribute__((always_inline)) inline void parse(int start, u16 len, char *buf);
    inline void colourTags(char *m, int length);
    inline void say_look(char *s, int from, int to);
    inline void readShortEntry(uint pos, u16 len, char *buf);
    void parseEntry(int pos, char *buf);
};
