#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "econio.h"
#include "mainMenu.h"
#include "states.h"
#include "terminalHelpers.h"

typedef enum {
    PLAY,
    SETTINGS,
    QUIT
} MenuOption;


const int MENU_ITEM_COUNT = 3;
const char* const MENU_NAMES[] = {
    [PLAY] = "Play",
    [SETTINGS] = "Settings",
    [QUIT] = "Quit"
};

/// @brief Draws one menu option at its position and selection state.
/// @param opt menu option to draw
/// @param ts terminal dimensions used to position the option
/// @param isSelected whether the option is currently selected
void drawMenuOpt(MenuOption opt, TerminalSize *ts, bool isSelected ){ //lehet const terminalsize kene
    int line = ts->h/2 - MENU_ITEM_COUNT/2;

    econio_gotoxy(ts->w/2 - (int)strlen(MENU_NAMES[opt])/2, line + opt);

    if(isSelected) econio_textbackground(COL_BLUE);

    printf(MENU_NAMES[opt]);

    if(isSelected) econio_textbackground(COL_BLACK);
}

/// @brief Converts a menu option to the corresponding application state.
/// @param opt menu option to convert
/// @return the corresponding application state
int mapToAppState(MenuOption opt){
    switch (opt)
        {
        case PLAY:
            return APPSTATE_GAME;
        case SETTINGS:
            return APPSTATE_SETTINGS;
        default:
            return APPSTATE_QUIT;
        }
}

/// @brief Draws all the menu items on screen
/// @param ts the size of the terminal (for centering text)
/// @param selectedMenuINdex witch menu item should be highlited
void drawMenu(TerminalSize *ts, int selectedMenuINdex){
    for (int i = 0; i < MENU_ITEM_COUNT; i++)
    {
        drawMenuOpt(i, ts, selectedMenuINdex == i);
    }
}


/// @brief does the main menu
/// @param settings contains the size of the terminal (at least we hope its that size)
/// @return the selected AppState
AppState mainMenu(Settings *settings) {
    TerminalSize *ts = &(settings->terminalSize);

    int selectedMenuINdex = 0;

    econio_clrscr();

    

    drawMenu(ts, selectedMenuINdex);
    
    int c = 0;
    while (true) {
        if(econio_kbhit())
        {
            int key = econio_getch();
            
            switch (key)
            {
            case 'w':
            case 'W':
            case KEY_UP:
                    drawMenuOpt(selectedMenuINdex, ts, false);

                    if(selectedMenuINdex == 0)
                        selectedMenuINdex = MENU_ITEM_COUNT - 1;
                    else selectedMenuINdex--;

                    drawMenuOpt(selectedMenuINdex, ts, true);
                break;

            
            case 's':
            case 'S':
            case KEY_DOWN:
                drawMenuOpt(selectedMenuINdex, ts, false);
                
                if(selectedMenuINdex == MENU_ITEM_COUNT-1)
                    selectedMenuINdex = 0;
                else selectedMenuINdex++;

                drawMenuOpt(selectedMenuINdex, ts, true);
                
                break;
                
                
            case 10:
            case 13:

            return mapToAppState(selectedMenuINdex);
            
            }
        }
        else{
            econio_sleep(1/30.0);
        }

        c++;
        if(TERMINAL_GETSIZE_SUPPORT && c == 15){ // ki lehetne szervezni egy funcba h mashol is legyen
            c = 0;
            TerminalSize prev = settings->terminalSize; 
            get_terminal_size(&settings->terminalSize);

            if(prev.w != settings->terminalSize.w || prev.h != settings->terminalSize.h){
                econio_clrscr();
                drawMenu(ts, selectedMenuINdex);
            }
        }
    }
}
