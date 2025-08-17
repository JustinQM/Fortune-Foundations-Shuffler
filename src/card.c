#include "card.h"

Card _card_init(Card_Type type, Card_Init_Opt opt)
{
    Card card = {.type = type};
    switch(card.type)
    {
	case MAJOR_ARCANA:
	    card.card.major.value = opt.major_arcana_value;
	    break;
	case MINOR_ARCANA:
	    card.card.minor.value = opt.minor_arcana_value;
	    card.card.minor.suit = opt.minor_arcana_suit;
	    break;
	default:
	    return (Card) { 0 };
	    break;
    }

    return card;
}

