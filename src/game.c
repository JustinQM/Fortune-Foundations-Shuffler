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
    if (stack_size >= MAX_STACK_SIZE)
    {
        //TODO: Do better error handling
        exit(1);
    }
    Card card = s->cards[stack_size];
    s->stack_size--;
    return card;
}

Card stack_peek(Stack* s)
{
    int stack_size = s->stack_size;
    if (stack_size == 0) return (Card) { .type = EMPTY };
    return s->cards[stack_size];
}

Board* init_board(void)
{
    Board* board = malloc(sizeof(Board));
    //Minor Foundation
    for (int suit = 0; suit <= COINS; suit++)
    {
	Stack* stack = &board->minor_foundation.stacks[suit];
        stack->type = MINOR_ARCANA_STACK;
	for (int value = ACE; value <= KING; value++)
	{
	    Card card = card_init(MINOR_ARCANA, .minor_arcana_value = value, .minor_arcana_suit = suit);
	    stack_push(stack, card);
	}
    }
    board->minor_foundation.is_freecell_in_use = false;

    //Major Foundation
    board->major_foundation.stacks[0].type = MAJOR_ARCANA_STACK;
    board->major_foundation.stacks[1].type = MAJOR_ARCANA_STACK;
    Stack* stack = &board->major_foundation.stacks[0];
    for (int value = 0; value <= WORLD; value++)
    {
	Card card = card_init(MAJOR_ARCANA, .major_arcana_value = value);
	stack_push(stack, card);
    }

    //Tableu
    for (int i = 0; i < TABLEU_STACKS; i++)
    {
        board->tableu.stacks[i].type = TABLEU_STACK;
    }

    return board;
}

bool can_place_card_on_card(Card card, Card target_card)
{
    if (card.type != target_card.type) return false;
    switch (card.type)
    {
        case MAJOR_ARCANA:
            int card_value = card.card.major.value;
            int target_card_value = target_card.card.major.value;
            if (target_card_value - card_value == 1) return true;
            else if (card_value - target_card_value == 1) return true;
            else return false;
            break;
        case MINOR_ARCANA:
            Minor_Arcana m_card = card.card.minor;
            Minor_Arcana m_target_card = target_card.card.minor;
            if (m_card.suit != m_target_card.suit) return false;
            if (m_target_card.value - m_card.value == 1) return true;
            else if (m_card.value - m_target_card.value == 1) return true;
            else return false;
            break;
        case EMPTY:
            return true;
            break;
        default:
            return false;
            break;
    }
}

bool can_place_card_on_stack(Board board, Card card, Stack s)
{
    switch (s.type)
    {
        case TABLEU_STACK:
        {
            if (s.stack_size == 0) return true;
            Card top_card = stack_peek(&s);
            return can_place_card_on_card(card, top_card);
            break;
        }
        case MINOR_ARCANA_STACK:
        {
            if (board.minor_foundation.is_freecell_in_use) return false;
            if (card.type == MINOR_ARCANA)
            {
                Card top_card = stack_peek(&s);
                if (can_place_card_on_card(card, top_card)) return true;
            }
            else return false;
            break;

        }
        case MAJOR_ARCANA_STACK:
        {
            if (card.type != MAJOR_ARCANA) return false;
            Card top_card = stack_peek(&s);
            if (top_card.type == EMPTY)
            {
                if (card.card.major.value == FOOL) return true;
                else if (card.card.major.value == WORLD) return true;
                else return false;
            }
            return can_place_card_on_card(card, top_card);
            break;
        }
        default:
            return false;
            break;

    }
    return false;
}
