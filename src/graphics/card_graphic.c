/*
Draws cards
*/
#include "deck.h"
#include "font.h"
#include "card_graphic.h"
#include "bitmap.h"
#include "draw.h"

/*
Author: Claude
        
Bad om snygga bitmaps för kort symboler
Context:
        ingen
*/
const unsigned char symbols[SYMBOL_COUNT][SYMBOL_H] = {
    [SYMBOL_CLUB]    = { 0x18, 0x3C, 0x3C, 0xDB, 0xFF, 0xDB, 0x18, 0x3C },
    [SYMBOL_DIAMOND] = { 0x18, 0x3C, 0x7E, 0xFF, 0x7E, 0x3C, 0x18, 0x00 },
    [SYMBOL_HEART]   = { 0x66, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C, 0x18, 0x00 },
    [SYMBOL_SPADE]   = { 0x18, 0x3C, 0x7E, 0xFF, 0xFF, 0x5A, 0x18, 0x3C },
};

/*
Author: Anton Lennström
Draws a card of a with a specific scale and origin 
*/
void draw_card(int x, int y, int scale, 
    Card card ) {

    if (card.hidden) {
        draw_rectangle(10, 14, x, y, 0x00, scale, 1);                         
        draw_rectangle(8, 12, x + scale, y + scale, 0xFF, scale, 0);          
        draw_rectangle(6, 10, x + 2 * scale, y + 2 * scale, 0xA0, scale, 0);  

        for (int r = 0; r < 10; r++) {
            for (int c = 0; c < 6; c++) {
                if ((r + c) % 2 == 0)
                    draw_pixel(x + (2 + c) * scale, y + (2 + r) * scale, 0xC0, scale);
            }
        }
        return;
    }
    
    draw_rectangle(10, 14, x, y, 0x00, scale, 1);
    draw_rectangle(8, 12, x + scale, y + scale, 0xFF, scale, 0);

    int offset_x = 3;
    int offset_y = 5;
    int red_color = 0xE0;
    int black_color = 0x00;

    switch (card.suit) {
        case 0:
            draw_bitmap_1bit(SYMBOL(SYMBOL_CLUB), x + (offset_x * scale), y + (offset_y * scale), black_color, scale / 2);
            break;
        case 1:
            draw_bitmap_1bit(SYMBOL(SYMBOL_DIAMOND), x + (offset_x * scale), y + (offset_y * scale), red_color, scale / 2);
            break;
        case 2:
            draw_bitmap_1bit(SYMBOL(SYMBOL_HEART), x + (offset_x * scale), y + (offset_y * scale), red_color, scale / 2);
            break;
        case 3:
            draw_bitmap_1bit(SYMBOL(SYMBOL_SPADE), x + (offset_x * scale), y + (offset_y * scale), black_color, scale / 2);
            break;
        default:
            break;
    }

    switch (card.value) {
        case 10:
            draw_char(x + scale, y + scale + (scale / 2), '1', 0x00, scale / 2);
            draw_char(x + scale + 6 * (scale / 2), y + scale + (scale / 2), '0', 0x00, scale / 2);
            draw_char(x + (5 * scale) - 6 * (scale / 2), y + (9 * scale), '1', 0x00, scale / 2);
            draw_char(x + (5 * scale), y + (9 * scale), '0', 0x00, scale / 2);
            break;
        case 11:
            draw_char(x + scale + (scale / 2), y + scale + (scale / 2), 'J', 0x00, scale / 2);
            draw_char(x + (5 * scale), y + (9 * scale), 'J', 0x00, scale / 2);
            break;
        case 12:
            draw_char(x + scale + (scale / 2), y + scale + (scale / 2), 'Q', 0x00, scale / 2);
            draw_char(x + (5 * scale), y + (9 * scale), 'Q', 0x00, scale / 2);
            break;
        case 13:
            draw_char(x + scale + (scale / 2), y + scale + (scale / 2), 'K', 0x00, scale / 2);
            draw_char(x + (5 * scale), y + (9 * scale), 'K', 0x00, scale / 2);
            break;
        case 14:
            draw_char(x + scale + (scale / 2), y + scale + (scale / 2), 'A', 0x00, scale / 2);
            draw_char(x + (5 * scale), y + (9 * scale), 'A', 0x00, scale / 2);
            break;
        default:
            draw_char(x + scale + (scale / 2), y + scale + (scale / 2), '0' + card.value, 0x00, scale / 2);
            draw_char(x + (5 * scale), y + (9 * scale), '0' + card.value, 0x00, scale / 2);
            break;
    }
}