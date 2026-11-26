#ifndef SNAKE_HELPERS_H
#define SNAKE_HELPERS_H

#include "states.h"

void snakeInit(Snake *s);
bool snakeAddFhirst(Snake *s, Point value);
bool snakeDeleteLast(Snake *s);
bool snakeFree(Snake *s);
int snakeGetLen(Snake *s);

#endif
