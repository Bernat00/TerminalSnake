#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "econio.h"
#include "settings.h"
#include "states.h"
#include "terminalHelpers.h"

const char settingsPath[] = "settings.txt";

void saveSettings(Settings *s){
    FILE *f = NULL;
    fopen_s(&f, settingsPath, "w");
    if(f != NULL){
        fprintf(f, "DIFFICULTY=%d\nWIDTH=%d\nHEIGHT=%d\nAUTO_RESIZE=%d", s->difficulty, s->terminalSize.w, s->terminalSize.h, s->autoResize);
        fclose(f);
    }
}

void initSettings(Settings *s){
    TerminalSize ts;

        ts.w = 120;
        ts.h = 40;

        s->difficulty = EASY;
        s->terminalSize = ts;
        s->autoResize = false;

        saveSettings(s);
}

void loadSettings(Settings *s){
    FILE *f = NULL;
    fopen_s(&f, settingsPath, "r");

    if(f == NULL){
        initSettings(s);
        return;
    }

    int settingValue;
    int tmp;
    
    tmp = fscanf_s(f, " DIFFICULTY=%d", &settingValue); //idk hogy lehetne ebbol loopot csinalni
    if(tmp == EOF || tmp == 0){
        initSettings(s);
        return;
    }
    else
        s->difficulty = (Difficulty)settingValue;


    tmp = fscanf_s(f, " WIDTH=%d", &settingValue);
    if(tmp == EOF || tmp == 0){
        initSettings(s);
        return;
    }
    else
        s->terminalSize.w = settingValue;


    tmp = fscanf_s(f, " HEIGHT=%d", &settingValue);
    if(tmp == EOF || tmp == 0){
        initSettings(s);
        return;
    }
    else
        s->terminalSize.h = settingValue;


    tmp = fscanf_s(f, " AUTO_RESIZE=%d", &settingValue);
    if(tmp == EOF || tmp == 0){
        initSettings(s);
        return;
    }
    else
        s->autoResize = settingValue != 0;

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
    HEIGHT,
    AUTO_RESIZE
} Setting;

void drawDifficulty(Settings *s, EconioColor backColor){
    printf("difficulty:      ");
    printf("<");
    econio_textbackground(backColor);
    printf("%s", difficultyToStr(s->difficulty));
    econio_textbackground(COL_BLACK);
    printf(">");
}

void drawTerminalH(Settings *s, EconioColor backColor){
    printf("terminal width:  ");
    printf("<");
    econio_textbackground(backColor);
    printf("%d", s->terminalSize.w);
    econio_textbackground(COL_BLACK);
    printf(">");
}

void drawTerminalW(Settings *s, EconioColor backColor){
    printf("terminal height: ");
    printf("<");
    econio_textbackground(backColor);
    printf("%d", s->terminalSize.h);
    econio_textbackground(COL_BLACK);
    printf(">");
}

void drawAutoResize(Settings *s, EconioColor backColor){
    printf("auto resize on open: ");
    printf("<");
    econio_textbackground(backColor);
    printf("%s", s->autoResize ? "on" : "off");
    econio_textbackground(COL_BLACK);
    printf(">");
}

void drawSettings(Settings *s, Setting selected){
    econio_gotoxy(0,0);
    drawDifficulty(s, selected == DIFFICULTY ? COL_BLUE : COL_BLACK);
    printf("          ");

    econio_gotoxy(0,2);
    printf("the below settings are not supported in all terminals");
    
    econio_gotoxy(0,4);
    drawTerminalH(s, selected == WIDTH ? COL_BLUE : COL_BLACK);
    printf("          ");

    econio_gotoxy(0,5);
    drawTerminalW(s, selected == HEIGHT ? COL_BLUE : COL_BLACK);
    printf("          ");

    econio_gotoxy(0,6);
    drawAutoResize(s, selected == AUTO_RESIZE ? COL_BLUE : COL_BLACK);
    printf("          ");
}

void moveSelection(Setting *selected, int direction){
    if(direction < 0){
        if(*selected == DIFFICULTY)
            *selected = AUTO_RESIZE;
        else
            (*selected)--;
    }
    else{
        if(*selected == AUTO_RESIZE)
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
    case AUTO_RESIZE:
        s->autoResize = !s->autoResize;
        break;
    }
}

void settingsMenu(Settings *s){
    Settings prev = *s;

    Setting selected = DIFFICULTY;

    econio_clrscr();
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
                return;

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