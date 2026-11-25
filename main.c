#include <stdio.h>
#include <stdbool.h>
#include "econio.h"
#include "mainMenu.c"
#include "game.c"
#include "terminalHelpers.h"
#include "settings.c"



/// @brief Starts the application and controls its main state loop.
int main() {
    econio_set_title("TerminalSnake");
    printf("\033[?25l");
    fflush(stdout);


    Settings settings;
    loadSettings(&settings);

    econio_clrscr();
    printf("w: %d\th: %d", settings.terminalSize.w, settings.terminalSize.h);
    econio_sleep(2);
    
    TerminalSize tmpTs;
    if (!get_terminal_size(&tmpTs)){
        printf("Terminal size detection unsupported!\n");
        econio_sleep(2);
        settings.terminalSize.w = 120;
        settings.terminalSize.h = 40;
    }
    else {
        TERMINAL_GETSIZE_SUPPORT = true;
    }

    if(!settings.autoResize){
        settings.terminalSize = tmpTs;
    }

    resizeTerminal(settings.terminalSize.w, settings.terminalSize.h);
    
    
    econio_clrscr();
    printf("w: %d\th: %d", settings.terminalSize.w, settings.terminalSize.h);
    econio_sleep(2);
    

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
        
        case APPSTATE_SETTINGS:
            settingsMenu(&settings);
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
