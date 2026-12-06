#ifndef INPUT_H
#define INPUT_H

extern volatile unsigned int time_since_start;
extern volatile int btn_pressed; 

enum press_result {NO_PRESS, SHORT_PRESS, LONG_PRESS};

int get_choice(int num_choice, void (*draw)(int choice, int fill), int reset_last_choice, int reset_last_fill);
int get_sw();
int button_down();

void enable_interrupt();
void enable_input();
void enable_timer();

#endif