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

        s->autoResize = false;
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

void settingsMenu(Settings *s){
    econio_clrscr();

    printf("difficulty:      <%s>", difficultyToStr(s->difficulty));
    printf("\n\n");
    printf("the below settings are not supported in all terminals (on thoose they do nothing)\n");
    printf("terminal width:  <%d>\n", s->terminalSize.w);
    printf("terminal height: <%d>\n", s->terminalSize.h);
}