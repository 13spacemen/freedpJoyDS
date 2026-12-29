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
      entry.word = newText(0x80);
      list = new StringList;
      cap = 0x800;
      html = newText(0x1000);
      mode = 0;
      line = newText(0x100);
      log = newText(0x200);
      *log = 0;
      text = newText(cap);
      raw = newText(cap);
      key = newText(0x80);
      joined = newText(cap);
      *text = *raw = *key = *joined = *html = *line = *entry.word = 0;
      found = false;
      fg = 0x7ce0;
      bg = 0x77bd;
    }
    void loadIndex(const char *name, FILE **pf, uint size, int **pstarts, char **pbuf, uint n);
    void openDictionary(const char *name, FILE **f, int *size);
    virtual void openAll();
    FILE *lexitronIndex = 0, *thaiIndex = 0, *cideIndex = 0, *wordnetIndex = 0, *thaiSoundIndex = 0, *englishSoundIndex = 0;  // the open index files, 0 if not there
    FILE *lexitron = 0, *thai = 0, *cide = 0, *wordnet = 0, *thaiSounds = 0, *englishSounds = 0;  // the texts
    gzFile cideZ = 0, wordnetZ = 0;  // or gzipped
    StringList *list = 0;      // the words found
    char unusedBytes1[4];
    u32 got = 0;               // bytes read by readMeaning
    int lexitronSize = 0, thaiSize = 0, wordnetSize = 0, cideSize = 0, thaiSoundsSize = 0, englishSoundsSize = 0;
    DictEntry entry;           // the one read last
    char *names[6] = {};       // the index files' contents
    int *index[6] = {};        // and where each entry starts in them
    char *line = 0;            // 0x100 bytes: a path, a title, the text to look up
    char *raw = 0;             // a meaning as the file has it
    u32 cap = 0;               // size of the text buffers
    char *key = 0;             // the word looked up
    char *joined = 0;
    char *text = 0;
    char *html = 0;
    short mode = 0;            // 0: all dictionaries, 1..3: one of them
    uint count = 0;            // words of the index read last
    bool stem = false;         // look for the word without its ending too: until one dictionary has it
    class Label *out = 0;      // the label the translation is for: its style ranges are filled
    short from = 0, to = 0;    // the header line in html
    u16 fg = 0, bg = 0;        // colours of the word classes (N. VT. ..)
    char *log = 0;             // what was found at the start, shown on the top screen
    bool found = false;
    bool exact = false;        // false: the key is shown after a "~"
    inline void logCredits();
    inline void readIndex(FILE *&f, char *&buf, uint size, int *&starts, uint n);
    inline void logNumber(const char *format, int n);
    inline void openZipped(const char *name, gzFile *f);
    inline void headLine2(char *all, char *one);
    inline void headLine(char *all, char *one);
    inline void unzipMeaning(void *&z);
    inline void colourWordClasses(char *m, int length);
    inline void colourSenses(char *s);
    inline void colourNumbers(char *s);
    inline void lookLexitron(int longest);  // part of translateEnglish
    inline void readLexitron(int res);
    void readEntry(int start, u16 len, char *buf);
    void listWords(char *prefix_, int *index, char *buf, int count);
    int longestWord(char *key, int *index_, char *buf, uint count_, const char *);
    void splitText(char *s, bool everyLetter);
    int findWord(char *key, int *index, char *buf, int count, char stem_);
    inline void readMeaning(DictEntry *where, FILE *file, int fileSize);
    int wordClassLength(char *s, u16 p);
    char *translateEnglish(char *word, int longest);
    char *translateWord(Label *label, char *word, int longest);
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
    inline int findThai(char *key, int *index, char *buf, int count);
    inline void parse(int start, u16 len, char *buf);
    inline void colourTags(char *m, int length);
    inline void say_look(char *s, int from, int to);
    void parseEntry(int pos, char *buf);
};
