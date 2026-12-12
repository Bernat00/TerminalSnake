#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>
#include <stdlib.h>
#include "econio.h"
#include "game.h"
#include "states.h"
#include "snakeHelpers.h"
#include "debugmalloc.h"


typedef enum
{
    NONE,
    SELF_OR_WALL,
    APPLE
} Collidable;

#ifdef _WIN32
const char snakeBody[] = "\xDB";
#else
const char snakeBody[] = "\xE2\x96\x88";
#endif

/// @brief Compares two integer positions for sorting
/// @param a pointer to the first position
/// @param b pointer to the second position
/// @return a negative value if a is smaller, a positive value if b is smaller, or zero if equal
int comparePositions(const void *a, const void *b){
    int positionA = *(const int *)a;
    int positionB = *(const int *)b;
    return (positionA > positionB) - (positionA < positionB);
}



/// @brief Determines whether the snake hit an apple, itself, or a wall.
/// @param gs current game state
/// @return the type of collision detected
Collidable collide(GameState *gs){
    TerminalSize *ts = &(gs->settings.terminalSize); //todo ez mennyire számít mókolásnak?
    SnakeNode *s = gs->snake.head;
    
    if(s->value.x == gs->apple.x && s->value.y == gs->apple.y)
        return APPLE;
    
    if(s->value.x < 0 || s->value.y < 0 || s->value.x == ts->w || s->value.y == ts->h)
        return SELF_OR_WALL;


    for(SnakeNode *tmp = s->next; tmp != NULL; tmp = tmp->next){
        if(s->value.x == tmp->value.x && s->value.y == tmp->value.y)
            return SELF_OR_WALL;
    }

    return NONE;
}


/// @brief Reads keyboard input and updates the snake direction.
/// @param gs game state whose snake direction may be updated
void handleInput(GameState *gs){ //ezt egy kissé tulgondoltam
    if(econio_kbhit()) {       
        int key = econio_getch();


        Direction dir = gs->snakeDirection;

        switch (key)
        {
        case 'w':
        case 'W':
        case KEY_UP:
            dir = UP;
            break;

        
        case 's':
        case 'S':
        case KEY_DOWN:
            dir = DOWN;
            break;

        
        case 'a':
        case 'A':
        case KEY_LEFT:
            dir = LEFT;
            break;

        
        case 'd':
        case 'D':
        case KEY_RIGHT:
            dir = RIGHT;
            break;
        
        }

        if (dir % 2 != gs->snakeDirection % 2)
            gs->snakeDirection = dir;
    }
}

/// @brief Calculates the next position of the snake's head.
/// @param gs current game state
/// @return the next head position
Point calcNextHeadPos(GameState *gs){
    Point next;
    next.x = gs->snake.head->value.x;
    next.y = gs->snake.head->value.y;

    switch (gs->snakeDirection)
    {
    case UP:
        next.y--;
        break;
    

    case DOWN:
        next.y++;
        break;
    

    case LEFT:
        next.x--;
        break;
    

    case RIGHT:
        next.x++;
        break;
    }

    return next;
}


/// @brief generates a random position for the apple and places it into the GameState and prints it on the sreen
/// @param gs the GameState
bool placeRandomApple(GameState *gs){
    int snakeLen = snakeGetLen(&gs->snake);
    int totalCells = gs->settings.terminalSize.w * gs->settings.terminalSize.h;
    int availableCells = totalCells - snakeLen;

    if (availableCells <= 0)
        return false;

    int *occupied = malloc(sizeof(int) * snakeLen);
    if (occupied == NULL) {
        return false;
    }

    int i = 0;
    for (SnakeNode *n = gs->snake.head; n != NULL; n = n->next, i++)
    {
        occupied[i] = n->value.x + (gs->settings.terminalSize.w * n->value.y);
    }

    qsort(occupied, snakeLen, sizeof(*occupied), comparePositions); //ez igy nem a legszebb

    int generated = rand() % availableCells;

    for (i = 0; i < snakeLen; i++)
    {
        if (occupied[i] <= generated)
            generated++;
        else
            break;
    }

    free(occupied);

    int y = generated / gs->settings.terminalSize.w;

    gs->apple.y = y;
    gs->apple.x = generated - y*gs->settings.terminalSize.w;

    econio_textcolor(COL_RED);
    econio_gotoxy(gs->apple.x, gs->apple.y);
    printf(snakeBody);
    return true;
}



/// @brief Runs the game loop until the snake collides.
/// @param gs current game state
/// @return the snake length when the game ends
int thaLoop(GameState *gs){
    /*
        wait
        get input
        modify snake in gamestate
        handle collide (apple, gameover)
        render
    */

    

    while(true){
        struct timespec start, end;
        timespec_get(&start, TIME_UTC);


        handleInput(gs);

        Point next = calcNextHeadPos(gs);
        snakeAddFhirst(&(gs->snake), next);

        switch (collide(gs))
        {
        case APPLE:
            econio_textcolor(COL_GREEN);
            econio_gotoxy(next.x, next.y);
            printf(snakeBody);
            if (!placeRandomApple(gs))
                return snakeGetLen(&gs->snake) - 4;
            break;


        case NONE:
            econio_textcolor(COL_GREEN); //ez se tul szep de idk
            econio_gotoxy(next.x, next.y);
            printf(snakeBody);

            econio_gotoxy(gs->snake.tail->value.x, gs->snake.tail->value.y);
            printf(" ");
            
            snakeDeleteLast(&(gs->snake));
            break;
        
        
        case SELF_OR_WALL:
            return snakeGetLen(&(gs->snake)) - 4;
        } 


        timespec_get(&end, TIME_UTC);

        double elapsedS =
            (end.tv_sec - start.tv_sec) +
            (end.tv_nsec - start.tv_nsec) / 1000000000.0;
        
            double toSleep;
            if (gs->snakeDirection == LEFT || gs->snakeDirection == RIGHT){
                toSleep = (gs->settings.difficulty/2) / 1000.0 - elapsedS;
            }
            else toSleep = gs->settings.difficulty / 1000.0 - elapsedS;

        if(toSleep > 0)
            econio_sleep(toSleep);

    }

    

}


/// @brief Initializes and runs a game using the supplied settings.
/// @param s game settings to use
void runGame(Settings *s){
    econio_clrscr();

    GameState gs;
    Snake snake;
    snakeInit(&snake);

    gs.settings = *s;
    gs.snake = snake;
    gs.snakeDirection = RIGHT;
    


    for (int i = 2; i >= 0; i--)
    {
        Point tmp;
        tmp.y = gs.settings.terminalSize.h/2;
        tmp.x = gs.settings.terminalSize.w/2 - i;
        snakeAddFhirst(&(gs.snake), tmp);
    }

    for(SnakeNode *n = gs.snake.head; n != NULL; n = n->next){
        econio_textcolor(COL_GREEN);
        econio_gotoxy(n->value.x, n->value.y);
        printf(snakeBody);
    }
    
    Point apple;
    apple.x = rand() % s->terminalSize.w;
    apple.y = rand() % s->terminalSize.h;

    if (apple.y == s->terminalSize.h/2){
        apple.y++;
    }

    gs.apple = apple;
    econio_textcolor(COL_RED);
    econio_gotoxy(apple.x, apple.y);
    printf(snakeBody);

    int score = thaLoop(&gs);
    snakeFree(&gs.snake);

    econio_textcolor(COL_WHITE);
    
    econio_clrscr();
    econio_gotoxy(s->terminalSize.w/2 - (score==0? 1 : (int)log10(score) + 7) / 2 , s->terminalSize.h/2);
    printf("score: %d", score);
    econio_sleep(2);
}