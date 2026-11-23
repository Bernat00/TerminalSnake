#include <stdio.h>
#include <stdbool.h>
#include "econio.h"
#include "mainMenu.c"
#include "game.c"
#include "terminalHelpers.h"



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
