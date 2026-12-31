// A question with the buttons "ok" and "cancel".
#pragma once
#include "label.h"

class AskBox : public Label {
public:
  enum Answer { None = -1, Cancel, Ok };
  Answer answer = None;

  AskBox();
  void ask(const char *question);
  void close();
  void handlePen();

private:
  void drawButtons();
};
