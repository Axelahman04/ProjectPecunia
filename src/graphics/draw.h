#ifndef DRAW_H
#define DRAW_H

#include "deck.h"

void draw_blank_background(char color);
void draw_menu(int choice);
void draw_ride_menu(int choice, int balance);
void draw_menu_buttons(int choice, int fill);
void draw_blackjack_menu(int choice, int balance);
void draw_blackjack_bet_amount(int choice, int fill);
void draw_blackjack_menu_buttons(int choice, int fill);

#endif