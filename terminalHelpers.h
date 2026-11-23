#ifndef TERMINAL_HELPERS_H
#define TERMINAL_HELPERS_H

#include <stdbool.h>
#include "states.h"

extern bool TERMINAL_GETSIZE_SUPPORT;

int get_terminal_size(TerminalSize *ts);
void resizeTerminal(int width, int height);
Settings loadSettings(void);

#endif
