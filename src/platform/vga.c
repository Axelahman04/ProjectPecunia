volatile int *const VGA_CTRL = (volatile int *) 0x04000100; 
volatile char *const VGA_BUFFER_0 = (volatile char *) 0x08000000; 
volatile char *const VGA_BUFFER_1 = (volatile char *) 0x08000000 + 320*240;
volatile char *CURRENT_BUFFER = VGA_BUFFER_1;

#define FRAME_WIDTH 320
#define FRAME_HEIGHT 240

/*
Author: Anton Lennström & Axel Åhman (modified from lecture slides)
Swaps which buffer is written to, and which is displayed.
*/
void swap_buffer() {

    *(VGA_CTRL + 1) = (unsigned int) CURRENT_BUFFER;

    *(VGA_CTRL + 0) = 0;

    while (*(VGA_CTRL + 3) & 1) {
        // wait
    }
    if (CURRENT_BUFFER == VGA_BUFFER_0) {
        CURRENT_BUFFER = VGA_BUFFER_1;
    } else {
        CURRENT_BUFFER = VGA_BUFFER_0;
    }
}

/*
Author: Anton Lennström
Changes color of pixel in the buffer at position x,y, can change multiple pixels  
*/
void draw_pixel(int x, int y, char color, int scale) {
    if (x < 0 || y < 0) {
        return;
    }

    int position = x + (y * FRAME_WIDTH);

    for (int i = 0; i < scale; i++) {
        for (int r = 0; r < scale; r++) {
            if ((position % FRAME_WIDTH) + i > (FRAME_WIDTH - 1) || (position / FRAME_HEIGHT) + r > (FRAME_HEIGHT -1)) {
                continue;
            }

            CURRENT_BUFFER[position + i + (r * FRAME_WIDTH)] = color;
        }
    }
}