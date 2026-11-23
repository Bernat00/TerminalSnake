#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "econio.h"
#include "states.h"
#include "terminalHelpers.h"

const char settingsPath[] = "settings.txt";

void saveSettings(Settings *s){
    FILE *f = fopen(settingsPath, 'w');

    fprintf(f, "DIFFICULTY=%d\nWIDTH=%d\nHEIGHT=%d", s->difficulty, s->terminalSize.w, s->terminalSize.h);
    fclose(f);
}

initSettingsFile(Settings *s){
    TerminalSize ts;

        ts.w = 120;
        ts.h = 40;

        s->difficulty = EASY;
        s->terminalSize = ts;

        saveSettings(s);
}

void loadSettings(Settings *s){
    FILE *f = fopen(settingsPath, 'r');
    
    
    if(f == NULL){
        fclose(f);
        initSettingsFile(s);
        return;
    }

    int tmp;
    fscanf(f, " DIFFICULTY=%d", s->difficulty);
    if(tmp == EOF || tmp == 0)
        initSettingsFile(s);

    fscanf(f, " WIDTH=%d", s->terminalSize.w);
    if(tmp == EOF || tmp == 0)
        initSettingsFile(s);

    fscanf(f, " HEIGHT=%d", s->terminalSize.h);
    if(tmp == EOF || tmp == 0)
        initSettingsFile(s);

    fclose(f);
}

char * difficultyToStr(Difficulty d){
    switch (d)
    {
    case EASY:
        return "easy";
    case MEDIUM:
        return "medium";
    case HARD:
        return "hard";
    
    
    default:
        return "undefined";
    }
}

typedef enum{
    DIFFICULTY,
    WIDTH,
    HEIGHT
} Setting;

void drawDifficulty(Settings *s, EconioColor backColor){
    printf("difficulty:      ");
    printf("<");
    econio_textbackground(backColor);
    printf("%s", difficultyToStr(s->difficulty));
    econio_textbackground(COL_WHITE);
    printf(">");
}

void drawTerminalH(Settings *s, EconioColor backColor){
    printf("terminal width:  ");
    printf("<");
    econio_textbackground(backColor);
    printf("%d", s->terminalSize.w);
    econio_textbackground(COL_WHITE);
    printf(">");
}

void drawTerminalW(Settings *s, EconioColor backColor){
    printf("terminal height: ");
    printf("<");
    econio_textbackground(backColor);
    printf("%d", s->terminalSize.h);
    econio_textbackground(COL_WHITE);
    printf(">");
}

void drawSettings(Settings *s, Setting selected){
    econio_clrscr();
    drawDifficulty(s, selected == DIFFICULTY ? COL_BLUE : COL_WHITE);
    printf("\n\n");
    printf("the below settings are not supported in all terminals (on thoose they do nothing)\n");
    drawTerminalH(s, selected == WIDTH ? COL_BLUE : COL_WHITE);
    printf("\n");
    drawTerminalW(s, selected == HEIGHT ? COL_BLUE : COL_WHITE);
}

void moveSelection(Setting *selected, int direction){
    if(direction < 0){
        if(*selected == DIFFICULTY)
            *selected = HEIGHT;
        else
            (*selected)--;
    }
    else{
        if(*selected == HEIGHT)
            *selected = DIFFICULTY;
        else
            (*selected)++;
    }
}

void changeDifficulty(Settings *s, int direction){
    if(direction < 0){
        if(s->difficulty == EASY)
            s->difficulty = HARD;
        else if(s->difficulty == MEDIUM)
            s->difficulty = EASY;
        else
            s->difficulty = MEDIUM;
    }
    else{
        if(s->difficulty == HARD)
            s->difficulty = EASY;
        else if(s->difficulty == EASY)
            s->difficulty = MEDIUM;
        else
            s->difficulty = HARD;
    }
}

void changeSelectedSetting(Settings *s, Setting selected, int direction){
    switch(selected){
    case DIFFICULTY:
        changeDifficulty(s, direction);
        break;
    case WIDTH:
        if(direction < 0){
            if(s->terminalSize.w > 20)
                s->terminalSize.w--;
        }
        else
            s->terminalSize.w++;
        resizeTerminal(s->terminalSize.w, s->terminalSize.h);
        break;
    case HEIGHT:
        if(direction < 0){
            if(s->terminalSize.h > 10)
                s->terminalSize.h--;
        }
        else
            s->terminalSize.h++;
        resizeTerminal(s->terminalSize.w, s->terminalSize.h);
        break;
    }
}

void settingsMenu(Settings *s){
    Settings prev;
    prev.difficulty = s->difficulty;
    prev.terminalSize = s->terminalSize;

    Setting selected = DIFFICULTY;

    drawSettings(s, selected);

    while(true){
        if(econio_kbhit()){
            int key = econio_getch();

            switch(key){
            case 'w':
            case 'W':
            case KEY_UP:
                moveSelection(&selected, -1);
                break;

            case 's':
            case 'S':
            case KEY_DOWN:
                moveSelection(&selected, 1);
                break;

            case 'a':
            case 'A':
            case KEY_LEFT:
                changeSelectedSetting(s, selected, -1);
                break;

            case 'd':
            case 'D':
            case KEY_RIGHT:
                changeSelectedSetting(s, selected, 1);
                break;

            case KEY_ESCAPE:
                *s = prev;

            case KEY_ENTER:
            case 13:
                saveSettings(s);
                return;
            }

            drawSettings(s, selected);
        }
        else{
            econio_sleep(1/30.0);
        }
    }
}