#include "draw.h"
#include "common.h"

/*
Author: Anton Lennström
converts a bitmap of size w*h into pixels on the screen, where an active bit 
becomes a drawn pixel of a specified color and scale (draws multiple pixels)
*/
void draw_bitmap_1bit(unsigned char *data, int w, int h,
    int x, int y, unsigned char color, int scale) {
   
    int start_x = x;
    int row_size = (w + 8 - 1) / 8;

    for (int r = 0; r < h; r++) {
        unsigned char* row = &data[r * row_size];
        for (int c = 0; c < w; c++) {
            unsigned char bit = (row[c / 8] >> (c % 8)) & 0x1;
            
            if (bit) {
                draw_pixel(x, y, color, scale);
            } 
            x += scale;
        }
        x = start_x;
        y += scale;
    }
}

/*
Author: Anton Lennström
Draws a rectangle on screen of a specific color. Also has the option of rounded corners,
which is implemented using "Primitive Decomposition", where 2 rectangels and 4 quarter circles
are used to created the final shape  
*/
void draw_rectangle(int w, int h, int x, int y, unsigned char color, int scale, int rounded) {
    int start_x = x;
    
    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            if (
                (r >= rounded && h - r - 1 >= rounded) ||
                (c >= rounded && w - c - 1 >= rounded) ||
                (inside_circle(rounded, c, rounded, r, rounded)) || 
                (inside_circle(w - rounded - 1, c, rounded, r, rounded)) ||
                (inside_circle(w - rounded - 1, c, h - rounded - 1, r, rounded)) ||
                (inside_circle(rounded, c, h - rounded - 1, r, rounded))
            )
                draw_pixel(x, y, color, scale);
            
            x += scale;
        }
        x = start_x;
        y += scale;
    }
}