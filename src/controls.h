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
    s16 answer = 0, lastAnswer = 0;  // -1: nothing touched
    Widget *owner = 0;
    char name[0x80] = {};      // what is asked about: the file to open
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
    void dragScrollBar();
    int pos = 0;               // the position in the text
    int total = 0;             // its length
    short thumb = 0;           // the thumb's y in pixels
    Widget *target = 0;        // the label it scrolls
    bool canHold = false;
    bool held = false;         // not drawn again while the pen is on it
    u8 heldFrames = 0;
    bool isHeld() { return held; }
    inline void setPos(int p);
    inline void draw();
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
    virtual int place() { return 0; }   // where the text shown begins in its file
    inline void putText(const char *s);
    void insertChar(u8 c);
    void caretMoved();
    virtual void showFrom(int p);
    virtual void scrollOn();
    virtual void scrollBack();
    void readAloud(Label *out);
    void readWordsAloud(Label *out);
    void longPressed();
    void handleTouch();
    void setColors(u16 fg, u16 bg) { this->fg = plainFg = fg; this->bg = plainBg = bg; }
    void setEditable() { editable = true; if (hasSelection) selection->yOff = 8; }
    void drawAll() { drawLabel(this); }      // the frame, the text and the scroll bar
    // a hidden label draws nothing
    void draw() { if (visible) drawAll(); }
    bool pressed = false;      // set by a long press
    ScrollBar *scrollBar = 0;
    bool hasScrollBar = false;
    Selection *selection = 0;  // its selection
    bool hasSelection = false;
    bool editable = false;
    u8 caretOffset = 0;        // columns added to the caret
    bool keepFocus = false;    // takes touches outside its rectangle
    bool pickedFirst = false;
    // editing at the caret (textEnd)
    inline void backspace();
    inline void del();
    inline void clear();
    // append, and keep the scroll bar in step
    void print(const char *s) { append(s); if (visible && hasScrollBar) scrollBar->total = textLen; }
    inline void pageDown();
    inline void touchText();
    inline void redrawField();
    inline short charIndexAt(u8 y, u8 x);
    inline void pickWordAt(u8 y, u8 x, bool byCell);
    void addSelection();
    void addScrollBar();
    void hide();
    inline void colourLines();
    void show();
};

// a label that shows a list of words
class WordList : public Label {
public:
    WordList(u8 x0, u8 x1, u8 y0, u8 y1);

    StringList *words = 0;
    void load(const StringStore &saved) { words->newestFirst = true; styled = true; memcpy(words->store, &saved, sizeof saved); }   // a list as the settings keep it
    inline void showWords();
    inline void refill();
    inline void showWordList();
};

// The files and directories of a directory, in two halves.
class FileBrowser : public Widget {
public:
    FileBrowser(u8 x0, u8 x1, u8 y0, u8 y1);
    void listDirectory();
    char *directory = 0, *message = 0, *unusedText, *fileName = 0, *error = 0, *unusedText2, *question = 0, *lastDirectory = 0;  // 0x100 bytes each
    DIR *dir = 0;
    char unusedBytes1[4];
    dirent *entry = 0;         // the one read last
    char unusedBytes2[4];
    Label *directoryList = 0, *fileList = 0;  // the two halves
    char *path = 0;
    bool wentUp = false;
    StringList directories, files;
    AskBox *ask = 0;
    inline void clear();
    inline void setPath(char *s);
    inline void setName(char *s);
    inline void redraw();
    inline void browseTo(char *open, char *q);
    inline void setVisible(bool v);
};

// A text file, read and shown block by block.
class TextView : public Label {
public:
    TextView(u8 x0, u8 x1, u8 y0, u8 y1);
    FILE *file = 0;            // the text shown block by block
    int size = 0;
    int filePos = 0;           // where the block starts
    virtual int place() { return filePos; }
    void openText(const char *path, int start);
    void drawPosition(int blank);
    virtual void scrollBack();
    virtual void scrollOn();
    virtual void showFrom(int to);
    char *block = 0;
    u16 blockSize = 0;
    u8 cornerColumn = 0;       // 0x17 with the corner of the top screen erased
    bool isOpen = false;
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
    IconBar(u8 x0, u8 x1, u8 y0, u8 y1, u8 a, u8 b);
    void drawIcons();
    char unusedBytes3[4];
    Frames *images = 0;        // the first one is not drawn, only its line
    Frames::iterator it;       // the drawing loops' iterator
    u8 column = 0, taken = 0, hover = 0, unusedIcon;  // the icon tapped (0xFF: none), the last one taken, the one under the stylus
    u8 w = 0, h = 0;           // size of an image in pixels
    u16 lineColor = 0;
    void show() { visible = true; drawIcons(); }
    inline void setVisible(bool v);
    void add(const u16 *picture) { images->insert(images->end(), picture); }
    inline void setPicture(const u16 *picture);  // for a bar with one picture
    int take() { taken = column; column = 0xff; return taken; }
    void tapIcons();
};

// The keyboard on the screen.
struct Key { u8 c, shifted, x, special; };   // x: its left edge in tiles; special: c selects a picture
class KeyPad : public Widget {
public:
    KeyPad(u8 x0, u8 x1, u8 y0, u8 y1);
    void buildLetterPage();
    void buildThaiPage();
    void drawKeyRow(Key *keys, u8 n, u8 row, u16 ink);
    void drawKeyboard();
    void handleKeys();
    void show() { visible = true; drawKeyboard(); }
    void setVisible(bool v) { visible = v; if (v) drawKeyboard(); else eraseBox(); }
    Key *rows[5] = {};         // the first page
    Key *rows2[5] = {};        // the second page
    u8 count[5] = {};          // keys in each row
    u8 n = 0, i = 0;           // keys in the row tapped; the key after the one tapped
    u8 count2[5] = {};
    short ch = 0;              // the character or command of the last key
    short last = 0;            // the one taken last
    Key *row = 0;              // the row tapped
    bool shift = false;
    bool tapped = false;
    bool page2 = false;
    Label *field = 0;          // the text that is edited
    inline bool hit();
    int take() { last = ch; ch = -1; return last; }
    u8 rowHeight = 0;          // in tiles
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
    u8 icon = 0, taken = 0;    // the icon tapped (0xFF: none), the last one taken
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

    TextView *view = 0;
    IconBar *menu = 0, *wordBar = 0, *readBar = 0;  // icon bars
    Label *fileName = 0;
    u8 icon = 0;
    char *word1 = 0, *word2 = 0, *word3 = 0, *lineWord = 0, *word = 0, *lastWord = 0, *selected = 0;
    bool openLast = false, openAtStart = false;
    int unusedA, unusedB;
    MainScreen *owner = 0;
    bool full[2] = {};         // an array: cleared in a loop
    Label *passedTitle = 0, *passedText = 0;
    bool showsDictionary = false, showsHistory = false;
    Label *meaning = 0, *title = 0;
    FileBrowser *browser = 0;
    WordList *phrases = 0, *words = 0;
    inline void hide();
    inline void redraw();

    inline void showContents(bool v);
    inline void setVisible(bool v);
    inline void showMeaning(Label *list);
    inline void lookUpSelection(Label *q, int keepPlace);
    inline void handlePage();
};

// The page of the dictionary (eDIC).
class DictionaryPage : public Widget {
public:
    DictionaryPage(u8 x0, u8 x1, u8 y0, u8 y1);

    KeyPad *keys = 0;          // the keyboard
    short key = 0;             // the keyboard's last key
    IconBar *menu = 0, *upperBar = 0, *lowerBar = 0;  // icon bars
    u8 icon = 0;               // the icon tapped last
    MainScreen *owner = 0;
    bool keysHidden = false, startAnew = false;
    char *lastWord = 0, *lastPicked = 0;
    WordList *matches = 0, *history = 0;
    Label *input = 0, *meaning = 0;
    bool passText = false;
    inline void hide();
    inline void show(bool v);
    inline void setVisible(bool v);
    inline bool enterWord();
    inline void redraw();
    void showPage();
    inline void handlePage();
};
