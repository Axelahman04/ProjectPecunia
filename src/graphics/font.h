/*
Contains all letters and numbers for printing, symbols
*/

#ifndef FONT_H
#define FONT_H

#define FONT_W     8
#define FONT_H     8
#define FONT_FIRST 32   // ' '
#define FONT_LAST  90   // 'Z'
#include "deck.h"

extern const unsigned char font8x8[FONT_LAST - FONT_FIRST + 1][FONT_H];


#define SYMBOL_W 8
#define SYMBOL_H 8

enum { SYMBOL_CLUB, SYMBOL_DIAMOND, SYMBOL_HEART, SYMBOL_SPADE, SYMBOL_COUNT };

extern const unsigned char symbols[SYMBOL_COUNT][SYMBOL_H];

#define SYMBOL(i)    symbols[i], SYMBOL_W, SYMBOL_H

void draw_char(int x, int y, char c, unsigned char color, int scale);
void draw_string(int x, int y, const char *s, unsigned char color, int scale);
void draw_card(int x, int y, int scale, 
    Card card );

#endif