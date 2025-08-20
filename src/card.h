#ifndef CARD_H
#define CARD_H

typedef enum
{
    MAJOR_ARCANA,
    MINOR_ARCANA,
    EMPTY,
} Card_Type;

typedef enum
{
    FOOL,
    MAGICIAN,
    PRIESTESS,
    EMPRESS,
    EMPEROR,
    HIEROPHANT,
    LOVERS,
    CHARIOT,
    STRENGTH,
    HERMIT,
    WHEEL,
    JUSTICE,
    HANGED_MAN,
    DEATH,
    TEMPERANCE,
    DEVIL,
    TOWER,
    STARS,
    MOON,
    SUN,
    JUDGEMENT,
    WORLD,
} Major_Arcana_Type;

typedef struct
{
    Major_Arcana_Type value;
} Major_Arcana;

typedef enum
{
    ACE = 1,
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING, 
} Minor_Arcana_Value;

typedef enum
{
    WANDS,
    SWORDS,
    CUPS,
    COINS,
} Minor_Arcana_Suit;

typedef struct
{
    Minor_Arcana_Value value;
    Minor_Arcana_Suit suit;
} Minor_Arcana;

typedef struct
{
    Card_Type type;
    union
    {
	Major_Arcana major;
	Minor_Arcana minor;
    } card;
} Card;

//Functions
typedef struct
{
    Major_Arcana_Type major_arcana_value;
    Minor_Arcana_Value minor_arcana_value;
    Minor_Arcana_Suit minor_arcana_suit;
} Card_Init_Opt;

Card _card_init(Card_Type type, Card_Init_Opt opt);
#define card_init(type, ...) \
    _card_init(type, (Card_Init_Opt) { __VA_ARGS__} )

#endif //CARD_H
