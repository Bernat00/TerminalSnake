#include <stdio.h>
#include <stdbool.h>
#include "econio.h"
#include "mainMenu.c"
#include "game.c"


#include <windows.h>

bool TERMINAL_GETSIZE_SUPPORT = false;



/// @brief Gets the current terminal dimensions.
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
Settings loadSettings(){
    TerminalSize ts;
    ts.w = 120;
    ts.h = 40;

    Settings tmp;
    tmp.autoResize = false;
    tmp.difficulty = EASY;
    tmp.terminalSize = ts; //ilyenkor melyiket érdemes hasznalni pointer vagy nem pointer

    return tmp;
}


/// @brief Starts the application and controls its main state loop.
int main() {
    econio_set_title("TerminalSnake");
    printf("\033[?25l"); //gpt azt mondta h ez hide-olja a cursort
    fflush(stdout);


    Settings settings = loadSettings();


    if (!get_terminal_size(&(settings.terminalSize))){
        printf("Terminal size detection unsupported!\n");
        settings.terminalSize.w = 120;
        settings.terminalSize.h = 4;
    }
    else TERMINAL_GETSIZE_SUPPORT = true;

    
        
    econio_sleep(2);
    
    econio_clrscr();
    printf("nagyon test");

    econio_rawmode();

    
    AppState state;
    do{
        state = mainMenu(&settings);
        econio_clrscr();

        switch (state)
        {
        case APPSTATE_GAME:
            runGame(&settings);
            break;
            

        case APPSTATE_QUIT:
        default:
            break;
        }
    }while(state != APPSTATE_QUIT);
    
    
    econio_normalmode();
    

    printf("\033[?25h");
    fflush(stdout);
    return 0;
}
