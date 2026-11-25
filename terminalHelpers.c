#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include "terminalHelpers.h"

bool TERMINAL_GETSIZE_SUPPORT = false;

/// @brief Gets the current terminal dimensions.
/// @param ts destination for the terminal dimensions
/// @return weather the terminal size was read successfully
bool get_terminal_size(TerminalSize *ts)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

    if (h == INVALID_HANDLE_VALUE || h == NULL)
        return false;

    CONSOLE_SCREEN_BUFFER_INFO info;

    if (!GetConsoleScreenBufferInfo(h, &info))
        return false;

    ts->w = info.srWindow.Right - info.srWindow.Left + 1;
    ts->h = info.srWindow.Bottom - info.srWindow.Top + 1;

    return true;
}


/// @brief Requests a terminal resize.
/// @param width requested terminal width
/// @param height requested terminal height
void resizeTerminal(int width, int height)
{
        printf("\033[8;%d;%dt", height, width);
        fflush(stdout);
}

