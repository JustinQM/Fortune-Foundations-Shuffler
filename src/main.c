#include <stdio.h>

#include "card.h"
#include "game.h"

int main(void)
{

    //this leaks memory :)
    Board* board = init_board();

    for (int j = 0; j <= COINS; j++)
    {
	for (int i = 0; i < board->minor_foundation.stacks[j].stack_size; i++)
	{
	    Card card = board->minor_foundation.stacks[j].cards[i];
	    printf("Got Card: %d %d\n", card.card.minor.value, card.card.minor.suit);
	}
    }

    for (int i = 0; i <= WORLD; i++)
    {
	Card card = board->major_foundation.stacks[0].cards[i];
	printf("Major Arcana: %d\n", card.card.major.value);
    }

    return 0;
}
