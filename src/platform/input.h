#ifndef INPUT_H
#define INPUT_H

int get_choice(int num_choice, void (*draw)(int choice, int fill));

void enable_interrupt(void);
void enable_input(void);
void enable_timer(void);

#endif