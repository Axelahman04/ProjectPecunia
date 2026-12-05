#ifndef COMMON_H
#define COMMON_H

void intToStr(int N, char *str);
int clamp(int value, int min, int max);

void wait_ms(unsigned int ms);

int inside_circle(int x_1, int x_2, int y_1, int y_2, int radie);

int is_inside(int value1, int value2, int value3);

int my_rand(void);
void my_srand(unsigned int seed);
int test_randomness();

#endif