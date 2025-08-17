#include "game.h"

#include <stdlib.h>

void stack_push(Stack* s, Card card)
{
    s->cards[s->stack_size] = card;
    s->stack_size = s->stack_size + 1;
}

Card stack_pop(Stack* s)
{
    int stack_size = s->stack_size;
    Card card = s->cards[stack_size];
    s->stack_size--;
    return card;
}

Board init_board(void)
{
    Board board = { 0 };
    //Minor Foundation
    for (int suit = 0; suit <= COINS; suit++)
    {
	for (int value = ACE; value <= KING; value++)
	{
	    Stack* stack = &board.minor_foundation.stacks[suit];
	    Card card = card_init(MINOR_ARCANA, .minor_arcana_value = value, .minor_arcana_suit = suit);
	    stack_push(stack, card);
	}
    }

    //Major Foundation
    for (int value = 0; value <= WORLD; value++)
    {
	Stack* stack = &board.major_foundation.stacks[0];
	Card card = card_init(MAJOR_ARCANA, .major_arcana_value = value);
	stack_push(stack, card);
    }

    return board;
}
