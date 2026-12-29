// What the pages are made of, and the pages. For the order of the classes see widget.h.
#pragma once
#include "widget.h"
#include "string_list.h"

// a box with a question or a message
class AskBox : public Widget {
public:
    AskBox(Widget *owner) : Widget(5, 0x1a, 4, 9) {
        this->owner = owner;
        bx1 = 0x1e;
        by1 = 9;
        tx1 = 0x1d;
        tx0++;
        ty1 = 8;
        ty0++;
        unusedB = 0;
        unusedA = 0;
        unusedC = 0;
        answer = -1;
        lastAnswer = -1;
        plainFg = 0x295f;
        fg = 0x295f;
    }
    inline void setText(const char *s);
    inline void show();        // the same
    void close() { answer = -1; lastAnswer = -1; Widget::hide(); }
    inline void hide();
    u8 unusedA, unusedB, unusedC;
    s16 answer, lastAnswer;    // -1: nothing touched
    Widget *owner;
    char name[0x80];           // what is asked about: the file to open
    inline void touchBars();
    inline void takeTouch();
    inline void askFileName(char *s);
};

// The scroll bar of a label; each knows the other.
class ScrollBar : public Widget {
public:
    ScrollBar(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1) {
        tx0 = x0;
        tx1 = x1;
        ty0 = y0;
        ty1 = y1;
        total = 0;
        pos = 0;
        thumb = 0;
        heldFrames = 0;
    }
    __attribute__((noinline)) void dragScrollBar();
    int pos;                   // the position in the text
    int total;                 // its length
    short thumb;               // the thumb's y in pixels
    Widget *target;            // the label it scrolls
    bool canHold;
    bool held;                 // not drawn again while the pen is on it
    u8 heldFrames;
    bool isHeld() { return held; }
    inline void setPos(int p);
    __attribute__((noinline)) inline void draw();
};

// A label: text in a rectangle, with a scroll bar and a selection if they are added.
class Label : public Widget {
public:
    Label(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1) {
        hasScrollBar = false;
        hasSelection = false;
        pressed = false;
        caretOffset = false;
        editable = false;
        keepFocus = false;
        pickedFirst = false;
    }
    virtual int place() {}
    inline void putText(const char *s);
    __attribute__((noinline)) void putText_ool(const char *s);   // the same, called
    __attribute__((noinline)) void insertChar(u8 c);
    __attribute__((noinline)) void caretMoved();
    virtual void showFrom(int p);
    virtual void scrollOn();
    virtual void scrollBack();
    __attribute__((noinline)) void readAloud(Label *out);
    __attribute__((noinline)) void readWordsAloud(Label *out);
    __attribute__((noinline)) void longPressed();
    __attribute__((noinline)) void handleTouch();
    void setColors(u16 fg, u16 bg) { this->fg = plainFg = fg; this->bg = plainBg = bg; }
    void setEditable() { editable = true; if (hasSelection) selection->yOff = 8; }
    void drawAll() __asm__("drawLabel");      // the frame, the text and the scroll bar
    // a hidden label draws nothing
    void draw() { if (visible) drawAll(); }
    bool pressed;              // set by a long press
    ScrollBar *scrollBar;
    bool hasScrollBar;
    Selection *selection;      // its selection
    bool hasSelection;
    bool editable;
    u8 caretOffset;            // columns added to the caret
    bool keepFocus;            // takes touches outside its rectangle
    bool pickedFirst;
    // editing at the caret (textEnd)
    inline void backspace();
    inline void del();
    inline void clear();
    // append, and keep the scroll bar in step
    void print(const char *s) { append(s); if (visible && hasScrollBar) scrollBar->total = textLen; }
    inline void pageDown();
    inline void syncLink();
    inline void touchText();
    inline void redrawField();
    inline short charIndexAt(u8 y, u8 x);
    inline bool penOnLabel();
    inline void pageDownByCall();
    __attribute__((always_inline)) inline void pickWordAt(u8 y, u8 x, bool byCell);
    __attribute__((noinline)) void addSelection();
    __attribute__((noinline)) void addScrollBar();
    void hide();
    __attribute__((noinline)) inline void colourLines();
    void show() __asm__("showLabel");
    void show_ool() __asm__("showLabel");
};

// a label that shows a list of words
class WordList : public Label {
public:
    NOINLINE WordList(u8 x0, u8 x1, u8 y0, u8 y1);

    StringList *words;
    void load(const StringStore &saved) { words->newestFirst = true; styled = true; memcpy(words->store, &saved, sizeof saved); }   // a list as the settings keep it
    inline void showWords();
    inline void refill();
    __attribute__((noinline)) inline void showWordList();
};

// The files and directories of a directory, in two halves.
class FileBrowser : public Widget {
public:
    NOINLINE FileBrowser(u8 x0, u8 x1, u8 y0, u8 y1);
    __attribute__((noinline)) void listDirectory();
    char *directory, *message, *unusedText, *fileName, *error, *unusedText2, *question, *lastDirectory;  // 0x100 bytes each
    DIR *dir;
    char unusedBytes1[4];
    dirent *entry;             // the one read last
    char unusedBytes2[4];
    Label *directoryList, *fileList;  // the two halves
    char *path;
    bool wentUp;
    StringList directories, files;
    AskBox *ask;
    inline void clear();
    inline void setPath(char *s);
    inline void setName(char *s);
    inline void redraw();
    inline void browseTo(char *open, char *q);
    inline void setVisible(bool v) __asm__("setBrowserVisible");
    void setVisible_ool(bool v) __asm__("setBrowserVisible");
};

// A text file, read and shown block by block.
class TextView : public Label {
public:
    NOINLINE TextView(u8 x0, u8 x1, u8 y0, u8 y1);
    FILE *file;                // the text shown block by block
    int size;
    int filePos;               // where the block starts
    virtual int place() { return filePos; }
    __attribute__((noinline)) void openText(const char *path, int start);
    __attribute__((noinline)) void drawPosition(int blank);
    virtual void scrollBack();
    virtual void scrollOn();
    virtual void showFrom(int to);
    char *block;
    u16 blockSize;
    u8 cornerColumn;           // 0x17 with the corner of the top screen erased
    bool isOpen;
    inline void readBlock(int pos);
    inline void moveBar();
    inline void moved();
    inline void redraw();
    inline void show(bool v);
    inline void blankTop(int a, int b);
};

// A row of pictures to tap.
class IconBar : public Widget {
public:
    NOINLINE IconBar(u8 x0, u8 x1, u8 y0, u8 y1, u8 a, u8 b);
    __attribute__((noinline)) void drawIcons();
    char unusedBytes3[4];
    Frames *images;            // the first one is not drawn, only its line
    Frames::iterator it;       // the drawing loops' iterator
    u8 column, taken, hover, unusedIcon;  // the icon tapped (0xFF: none), the last one taken, the one under the stylus
    u8 w, h;                   // size of an image in pixels
    u16 lineColor;
    void show() { visible = true; drawIcons(); }
    inline void setVisible(bool v);
    void add(u16 *picture) { images->insert(images->end(), picture); }
    NO_BODY inline void setPicture(u16 *picture);  // for a bar with one picture
    int take() { taken = column; column = 0xff; return taken; }
    __attribute__((noinline)) void tapIcons();
};

// The keyboard on the screen.
struct Key { u8 c, shifted, x, special; };   // x: its left edge in tiles; special: c selects a picture
class KeyPad : public Widget {
public:
    NOINLINE KeyPad(u8 x0, u8 x1, u8 y0, u8 y1);
    __attribute__((noinline)) void buildLetterPage();
    __attribute__((noinline)) void buildThaiPage();
    void drawKeyRow(Key *keys, u8 n, u8 row, u16 ink);
    __attribute__((noinline)) void drawKeyboard();
    __attribute__((noinline)) void handleKeys();
    void show() { visible = true; drawKeyboard(); }
    void setVisible(bool v) { visible = v; if (v) drawKeyboard(); else eraseBox(); }
    Key *rows[5];              // the first page
    Key *rows2[5];             // the second page
    u8 count[5];               // keys in each row
    u8 n, i;                   // keys in the row tapped; the key after the one tapped
    u8 count2[5];
    short ch;                  // the character or command of the last key
    short last;                // the one taken last
    Key *row;                  // the row tapped
    bool shift;
    bool tapped;
    bool page2;
    Label *field;              // the text that is edited
    inline bool hit();
    int take() { last = ch; ch = -1; return last; }
    u8 rowHeight;              // in tiles
    inline void clearField();
};

// The three pictures of the start page.
class PageIcons : public Widget {
public:
    PageIcons(u8 x0, u8 x1, u8 y0, u8 y1) : Widget(x0, x1, y0, y1) {
        icon = 0xff;
        taken = 0xff;
        color = 0;
    }
    u8 icon, taken;            // the icon tapped (0xFF: none), the last one taken
    int take() { taken = icon; icon = 0xff; return taken; }
    inline void tick();
    inline void copyImage(const u16 *img, int x, int y, int w, int h);
    inline void drawImages(const u16 *a, const u16 *b, const u16 *c);  // the three icons and the frame
};

class MainScreen;   // the top screen (main_screen.h)
// The page that shows a text (eTXT).
class ReaderPage : public Widget {
public:
    ReaderPage(u8 x0, u8 x1, u8 y0, u8 y1);

    TextView *view;
    IconBar *menu, *wordBar, *readBar;  // icon bars
    Label *fileName;
    u8 icon;
    char *word1, *word2, *word3, *lineWord, *word, *lastWord, *selected;
    bool openLast, openAtStart;
    int unusedA, unusedB;
    MainScreen *owner;
    bool full[2];              // an array: cleared in a loop
    Label *passedTitle, *passedText;
    bool showsDictionary, showsHistory;
    Label *meaning, *title;
    FileBrowser *browser;
    WordList *phrases, *words;
    inline void hide();
    inline void redraw();

    inline void showContents(bool v);
    __attribute__((noinline, noclone)) inline void setVisible(bool v);
    __attribute__((noinline)) inline void showMeaning(Label *list);
    __attribute__((noinline)) ROM_BODY inline void lookUpSelection(Label *q, int keepPlace);
    ROM_BODY inline void handlePage();
};

// The page of the dictionary (eDIC).
class DictionaryPage : public Widget {
public:
    NOINLINE DictionaryPage(u8 x0, u8 x1, u8 y0, u8 y1);

    KeyPad *keys;              // the keyboard
    short key;                 // the keyboard's last key
    IconBar *menu, *upperBar, *lowerBar;  // icon bars
    u8 icon;                   // the icon tapped last
    MainScreen *owner;
    bool keysHidden, startAnew;
    char *lastWord, *lastPicked;
    WordList *matches, *history;
    Label *input, *meaning;
    bool passText;
    inline void hide();
    inline void show(bool v);
    inline void setVisible(bool v);
    inline bool enterWord();
    inline void redraw();
    void showPage();
    inline void handlePage();
};
