#ifndef BITMAP_H
#define BITMAP_H

void draw_bitmap_1bit(const unsigned char *data, int w, int h,
                      int x, int y, unsigned char color, int scale);
void draw_rectangle(int w, int h, int x, int y, unsigned char color, int scale, int rounded);

#endif