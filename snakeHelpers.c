#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include "econio.h"
#include "snakeHelpers.h"
#include "states.h"
#include "debugmalloc.h"


/// @brief Initializes an empty snake.
/// @param s snake to initialize
void snakeInit(Snake *s){
    s->head = NULL;
    s->tail = NULL;
}


/// @brief Adds a node with the given point to the snake's head.
/// @param s snake to modify
/// @param value point to add to the snake
/// @return true if the node was added, otherwise false
bool snakeAddFhirst(Snake *s, Point value){ //todo megkerdezni h erdemes e az ilyewneket pointerrel?
    if(s == NULL){
        return false;
    }

    SnakeNode *node = (SnakeNode*)malloc(sizeof(SnakeNode)); 
    if(node == NULL){
        return false;
    }
    node->value = value;
    node->prev = NULL;

    if(s->head == NULL){
        s->head = node;
        s->tail = node;
        node->next = NULL;
        return true;
    }

    node->next = s->head;
    s->head->prev = node;
    s->head = node;
    return true;
}

/// @brief Removes the last node from the snake.
/// @param s snake to modify
/// @return true if the node was removed, otherwise false
bool snakeDeleteLast(Snake *s) {
    if (s == NULL || s->tail == NULL)
        return false;

    SnakeNode *oldTail = s->tail;
    s->tail = oldTail->prev;

    if (s->tail == NULL) {
        s->head = NULL;
    } else {
        s->tail->next = NULL;
    }

    free(oldTail);
    return true;
}

/// @brief Releases all nodes owned by the snake.
/// @param s snake whose nodes should be released
/// @return true if the snake was released, otherwise false
bool snakeFree(Snake *s){
    if(s == NULL || s->head == NULL || s->tail == NULL){
        return false;
    }

    SnakeNode *n = s->head;
    while(n != NULL){
        SnakeNode *tmp = n;
        n = n->next;

        free(tmp);
    }

    return true;
}

/// @brief Returns the number of nodes in the snake.
/// @param s snake to count
/// @return the number of nodes, or -1 for an invalid or empty snake
int snakeGetLen(Snake *s){
    if(s == NULL || s->head == NULL || s->tail == NULL){
        return -1;
    }

    int c = 0;
    
    for(SnakeNode *n = s->head; n != NULL; n = n->next){
        c++;
    }

    return c;
}





