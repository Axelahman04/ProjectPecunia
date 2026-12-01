#include "draw.h"
#include "common.h"

int max(int a, int b);

//Not used at the moment
void memcp(unsigned char* array_a, unsigned char* array_b, int size) {
    for (int i = 0; i < size; i++) {
        array_a[i] = array_b[i];
    }
}

void draw_bitmap_1bit(const unsigned char *data, int w, int h,
    int x, int y, unsigned char color, int scale) {
   
    int start_x = x;
    int row_size = (w + 8 - 1) / 8;

    for (int r = 0; r < h; r++) {
        unsigned char* row = &data[r * row_size];
        for (int c = 0; c < w; c++) {
            unsigned char bit = (row[c / 8] >> (c % 8)) & 0x1;
            
            if (bit) {
                draw_react(x, y, color, scale);
            } 
            x += scale;
        }
        x = start_x;
        y += scale;
    }
}

void draw_rectangle(int w, int h, int x, int y, unsigned char color, int scale, int rounded) {
    int start_x = x;
    int start_y = y;
    
    for (int r = 0; r < h; r++) {
        for (int c = 0; c < w; c++) {
            if (r >= rounded && h - r - 1 >= rounded) {
                draw_react(x, y, color, scale);
            }

            if (c >= rounded && w - c - 1 >= rounded) {
                draw_react(x, y, color, scale);
            }

            if (inside_circle(rounded, c, rounded, r, rounded)) {
                draw_react(x, y, color, scale);
            }

            if (inside_circle(w - rounded - 1, c, rounded, r, rounded)) {
                draw_react(x, y, color, scale);
            }
            
            if (inside_circle(w - rounded - 1, c, h - rounded - 1, r, rounded)) {
                draw_react(x, y, color, scale);
            }

            if (inside_circle(rounded, c, h - rounded - 1, r, rounded)) {
                draw_react(x, y, color, scale);
            }
            
            x += scale;
        }
        x = start_x;
        y += scale;
    }
}