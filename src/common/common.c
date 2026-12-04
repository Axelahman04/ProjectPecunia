#include "input.h"

#define MAX_DECKS 8

extern volatile unsigned int time_since_start;

// ------------ AI GENERATED (gemini) ------

// TA BORT

// 1. Read the RISC-V internal cycle counter
unsigned int get_cycles() {
    unsigned int cycles;
    // 'rdcycle' is a standard RISC-V instruction that returns the 
    // number of clock cycles executed since the processor booted.
    asm volatile ("rdcycle %0" : "=r" (cycles));
    return cycles;
}

// 2. Linear Congruential Generator (from previous step)
static unsigned int next = 1;

void my_srand(unsigned int seed) {
    next = seed;
}

int my_rand(void) {
    next = next * 1103515245 + 12345;
    return (unsigned int)(next / 65536) % 32768;
}

//===============================================================

//Int to string function from https://www.geeksforgeeks.org/c/how-to-convert-an-integer-to-a-string-in-c/

void intToStr(int N, char *str) {
    int i = 0;
  
    // Save the copy of the number for sign
    int sign = N;

    // If the number is negative, make it positive
    if (N < 0)
        N = -N;

    // Extract digits from the number and add them to the
    // string
    while (N > 0) {
      
        // Convert integer digit to character and store
      	// it in the str
        str[i++] = N % 10 + '0';
      	N /= 10;
    } 

    // If the number was negative, add a minus sign to the
    // string
    if (sign < 0) {
        str[i++] = '-';
    }

    // Null-terminate the string
    str[i] = '\0';

    // Reverse the string to get the correct order
    for (int j = 0, k = i - 1; j < k; j++, k--) {
        char temp = str[j];
        str[j] = str[k];
        str[k] = temp;
    }
}

//=============================================================================

/*
=========================================================================================
                                    General functions
=========================================================================================
*/

int clamp(int value, int min, int max) {
    if (value < min)
        return min;
    else if (value > max)
        return max;
    
    return value;
}

int max(int a, int b) {
    if (a < b)
        return b;
    return a;
}

void wait_ms(unsigned int ms) {
    unsigned int start = time_since_start;
    while (time_since_start - start < ms) {}
}

int inside_circle(int x_1, int x_2, int y_1, int y_2, int radie) {
    int dx = x_1 - x_2;
    int dy = y_1 - y_2;
    return (dx * dx) + (dy * dy) <= radie * radie;
}

int is_inside(int value1, int value2, int value3) {
    int high;
    int low;
    
    if (value1 > value2){
        high = value1;
        low = value2;
    }

    if (value2 > value1){
        high = value2;
        low = value1;
    }   

    if (value1 == value2){
        low = value1;
        high = value1;
    }   
    
    return low <= value3 && value3 <= high;
}

