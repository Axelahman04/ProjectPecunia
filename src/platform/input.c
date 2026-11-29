volatile int *btn_pointer = (volatile int*)0x040000d0;
volatile int *timeout_pointer = (volatile int*)0x04000020;
volatile int btn_pressed = 0;
volatile int time_since_start = 0;

int get_sw(void){
  volatile int* switch_values = (volatile int*) 0x04000010;
  return (*switch_values & 0x3FF);
}

void enable_input() {
    *(btn_pointer + 3) = 1;
    *(btn_pointer + 2) = 1;
}

void enable_timer() {
    volatile int* control_pointer = (volatile int *)0x04000024;
    volatile int* periodh_pointer = (volatile int *)0x0400002c;
    volatile int* periodl_pointer = (volatile int *)0x04000028;

    *periodh_pointer = 0x0016;
    *periodl_pointer = 0xE360;

    *control_pointer = 0b111;
}

int get_input() {
    //Wait for input
    while(btn_pressed == 0){}

    int confirm = get_sw() & 1;

    for (volatile int i = 0; i < 500000; i++) {}

    btn_pressed = 0;

    return confirm;
}

//Choice function for choosing between any number of options 
int get_choice(int num_choice){
    volatile int *leds = (volatile int*)0x04000000;

    int choice = 0;
    int response = 0;

    *leds = 1; // LED 0 on = choice 0

    while(response == 0){
        //Get input
        response = get_input();

        //Confirm
        if(response == 1)
            return choice;

        choice = (choice + 1) % num_choice;

        *leds = (1 << choice); // LED 0 = choice 0, LED 1 = choice 1

        //Also update screen to indicate that choice changed
    }
    return choice;
}

void handle_interrupt(unsigned cause){
    switch(cause){
        //Button Interrupt
        case 16:
            int timer_status = *timeout_pointer & 0x1;

            if (timer_status){
                *timeout_pointer &= 0xFFFFFFFE;
                time_since_start++;
            }
        case 18:
            *(btn_pointer + 3) = 0;
            btn_pressed = 1;
    }
}