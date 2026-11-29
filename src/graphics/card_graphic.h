/*
Contains all letters and numbers for printing, symbols
*/

#ifndef CARD_GRAPHIC_H
#define CARD_GRAPHIC_H

#include "deck.h"

#define SYMBOL_W 8
#define SYMBOL_H 8

enum { SYMBOL_CLUB, SYMBOL_DIAMOND, SYMBOL_HEART, SYMBOL_SPADE, SYMBOL_COUNT };

extern const unsigned char symbols[SYMBOL_COUNT][SYMBOL_H];

#define SYMBOL(i)    symbols[i], SYMBOL_W, SYMBOL_H

void draw_card(int x, int y, int scale, Card card );

#endif