#ifndef GAME_H
#define GAME_H

#include "card.h"

/*
Board
    Major_Foundation - 2 stacks (random split at the start)
    Minor_Foundation - 4 stacks
    Tableu - 11 cols wide

*/

#define MAX_STACK_SIZE 50
typedef struct
{
    int stack_size;
    Card cards[MAX_STACK_SIZE];
} Stack;

#define TABLEU_STACKS 11
typedef struct
{
    Stack stacks[TABLEU_STACKS]; 
} Tableu;

#define MAJOR_FOUNDATION_STACKS 2
typedef struct
{
    Stack stacks[MAJOR_FOUNDATION_STACKS];
} Major_Foundation;

#define MINOR_FOUNDATION_STACKS 4
typedef struct
{
    Stack stacks[MINOR_FOUNDATION_STACKS];
} Minor_Foundation;

typedef struct
{
    Major_Foundation major_foundation;
    Minor_Foundation minor_foundation;
    Tableu tableu;
} Board;


//Functions
void stack_push(Stack* s, Card card);
Card stack_pop(Stack* s);
Board init_board(void);

#endif //GAME_H
