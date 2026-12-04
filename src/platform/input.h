#ifndef INPUT_H
#define INPUT_H

extern volatile unsigned int time_since_start;

int get_choice(int num_choice, void (*draw)(int choice, int fill), int reset_last_choice, int reset_last_fill);

void enable_interrupt(void);
void enable_input(void);
void enable_timer(void);

#endif