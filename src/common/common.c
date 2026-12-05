/*
File with common/shared functions
*/

extern volatile unsigned int time_since_start;

/*
=========================================================================================
                                Randomness functions
=========================================================================================
*/


/*
Author: Microsoft (MSVC) 
wikipedia: https://en.wikipedia.org/wiki/Linear_congruential_generator
Randomness generator implementation
*/

static unsigned int next = 1;

void my_srand(unsigned int seed) {
    next = seed;
}

int my_rand(void) {
    next = next * 214013 + 2531011;
    return (next / 65536) % 32768;
}

/*
Author: Anton Lennström
A quick test that returns the average of mulitple 
results of my_rand() with multiple different seeds 
*/
int test_randomness() {
    unsigned int random_seeds[10] = {
        101, 202, 321783, 39492, 7777777,
        314159265, 8675309, 5551234, 192837465, 404040404
    };

    int total_sum = 0;

    for (int i = 0; i < 10; i++) {
        my_srand(random_seeds[i]);

        for (int r = 0; r < 100000; r++) {
            total_sum += my_rand() % 101;
        }
    }

    return total_sum / 1000000;
}

//===============================================================


/*
Author: GeeksForGeeks (modified)
Int to string function from https://www.geeksforgeeks.org/c/how-to-convert-an-integer-to-a-string-in-c/

Added check when 0, so that '0' works 
*/

void intToStr(int N, char *str) {
    int i = 0;

    if (N == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }
  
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


/*
Author: Anton Lennström
Clamps the values of a number 
*/
int clamp(int value, int min, int max) {
    if (value < min)
        return min;
    else if (value > max)
        return max;
    
    return value;
}

/*
Author: Anton Lennström
Finds the max between 2 values
*/
int max(int a, int b) {
    if (a < b)
        return b;
    return a;
}

/*
Author: Anton Lennström
Waits a specified amount of time using the clock interupts
*/
void wait_ms(unsigned int ms) {
    unsigned int start = time_since_start;
    while (time_since_start - start < ms) {}
}

/*
Author: Anton Lennström
Check whether or not a point is inside a circle
*/
int inside_circle(int x_1, int x_2, int y_1, int y_2, int radie) {
    int dx = x_1 - x_2;
    int dy = y_1 - y_2;
    return (dx * dx) + (dy * dy) <= radie * radie;
}

/*
Author: Axel Åhman
Returns if a value1 is between values2 and value3 
*/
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

