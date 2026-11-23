#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include "terminalHelpers.h"

bool TERMINAL_GETSIZE_SUPPORT = false;

// @brief Gets the current terminal dimensions.
/// @param ts destination for the terminal dimensions
/// @return nonzero if the terminal size was read successfully, otherwise zero
int get_terminal_size(TerminalSize *ts)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);

    if (h == INVALID_HANDLE_VALUE || h == NULL)
        return 0;

    CONSOLE_SCREEN_BUFFER_INFO info;

    if (!GetConsoleScreenBufferInfo(h, &info))
        return 0;

    ts->w = info.srWindow.Right - info.srWindow.Left + 1;
    ts->h = info.srWindow.Bottom - info.srWindow.Top + 1;

    return 1;
}


/// @brief Requests a terminal resize.
/// @param width requested terminal width
/// @param height requested terminal height
void resizeTerminal(int width, int height)
{
    printf("\033[8;%d;%dt", height, width);
    fflush(stdout);
}


/// @brief Creates the default game settings.
/// @return the default game settings
Settings loadSettings(void)
{
    TerminalSize ts;
    ts.w = 120;
    ts.h = 40;

    Settings tmp;
    tmp.autoResize = false;
    tmp.difficulty = EASY;
    tmp.terminalSize = ts; //ilyenkor melyiket érdemes hasznalni pointer vagy nem pointer

    return tmp;
}
