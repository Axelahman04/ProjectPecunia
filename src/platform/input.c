/*
Handels inputs
*/
#include "main.h"
#include "input.h"

volatile int *btn_pointer = (volatile int*)0x040000d0;
volatile int *timeout_pointer = (volatile int*)0x04000020;
volatile int *leds = (volatile int*)0x04000000;
volatile int btn_pressed = 0;
volatile unsigned int time_since_start = 0;
volatile int choice = 0;
volatile int last_fill = -1;

#define HOLD_MS 1000
#define UPDATE_FREQ 50

volatile int press_start = __INT_MAX__;

/*
Author: Anton Lennström & Axel Åhman (taken from lab 3)
Gets the state of the switches
*/
int get_sw(){
  volatile int* switch_values = (volatile int*) 0x04000010;
  return (*switch_values & 0x3FF);
}

/*
Author: Anton Lennström & Axel Åhman (taken from lab 3)
Gets state of key 1 (button)
*/
int button_down() {
    return *btn_pointer & 0x1;
}

/*
Author: Anton Lennström & Axel Åhman (taken from lab 3)
Enables button inputs
*/
void enable_input() {
    *(btn_pointer + 3) = 1;
    *(btn_pointer + 2) = 1;
}

/*
Author: Anton Lennström & Axel Åhman (taken from lab 3)
Enables timer and sets period
*/
void enable_timer() {
    volatile int* control_pointer = (volatile int *)0x04000024;
    volatile int* periodh_pointer = (volatile int *)0x0400002c;
    volatile int* periodl_pointer = (volatile int *)0x04000028;

    *periodh_pointer = 0x0016;
    *periodl_pointer = 0xE360;

    *control_pointer = 0b111;
}

/*
Author: Anton Lennström
Shows how many ms since a start
*/
unsigned int ms_since(unsigned int start) {
    return time_since_start - start; 
}

/*
Author: Anton Lennström
Polls button to see state of a press, sees how long a press is and returns the appropriate state
*/
enum press_result poll_button() {
    int button_pressed = button_down();

    if (!button_pressed) {
        if (press_start == __INT_MAX__)
            return NO_PRESS;

        unsigned int press_time = ms_since(press_start);
        press_start = __INT_MAX__;

        if(press_time < UPDATE_FREQ) {
            return NO_PRESS;
        } else if(press_time < HOLD_MS) {
            return SHORT_PRESS;
        }
        return LONG_PRESS;
    }

    if (press_start > time_since_start)
        press_start = time_since_start;
    return NO_PRESS;
}

/*
Author: Anton Lennström
Returns progress off press depending on how long the press is
*/
int hold_progress() {
    int step = HOLD_MS / 4;

    if (press_start == __INT_MAX__) 
        return 0;

    if (ms_since(press_start) < step) {
        return 0;
    } else if (ms_since(press_start) < 2 * step) {
        return 1;
    } else if (ms_since(press_start) < 3 * step) {
        return 2;
    } else if (ms_since(press_start) < 4 * step) {
        return 3;
    } 
    return 4;
}
/*
Author: Anton Lennström & Axel Åhman
Handles user interaction using button, either changes 
and displays state of choice, or confirms and returns choice, 
depending on what type of press was made   
*/
int get_choice(int num_choice, void (*draw)(int choice, int fill), int reset_last_choice, int reset_last_fill) {
    enum press_result state = poll_button();
    int fill = hold_progress();

    state = next_choice();

    if (state == LONG_PRESS) {
        int picked = choice;

        draw(reset_last_choice ? -1 : choice, reset_last_fill ? 0 : last_fill);
        draw(reset_last_choice ? -1 : choice, reset_last_fill ? 0 : last_fill);

        choice = 0;
        last_fill = -1;
        return picked;
    }

    if (state == SHORT_PRESS) {
        choice = (choice + 1) % num_choice;
    }

    if (state == SHORT_PRESS || fill != last_fill) {
        draw(choice, fill);
        last_fill = fill;
    }

    return -1;
}

/*
Author: Anton Lennström & Axel Åhman (taken from lab 3)
Handles clock interupts and updates time_since_start
*/
void handle_interrupt(unsigned cause){
    switch(cause){
        case 16:
            int timer_status = *timeout_pointer & 0x1;

            if (timer_status){
                *timeout_pointer &= 0xFFFFFFFE;
                time_since_start += UPDATE_FREQ;
            }
            break;
    }
}