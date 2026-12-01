#ifndef DRAW_H
#define DRAW_H

#include "blackjack.h"

void draw_react(int x, int y, char color, int scale);

void draw_blank_background(char color);

void draw_menu(int choice);
void draw_menu_buttons(int choice, int fill);

void draw_game_menu(int choice, int balance, int start_bet, int game_type);
void draw_game_bet_amount(int choice, int fill);
void draw_game_menu_buttons(int choice, int fill);

void draw_blackjack_playing(int choice, struct blackjack* game);
void draw_blackjack_playing_cards(struct blackjack* game, int update_buffer);
void draw_blackjack_playing_buttons(int choice, int fill);

void draw_blackjack_end(int choice, struct blackjack* game, int end_state, float bet_multiplier);
void draw_blackjack_end_buttons(int choice, int fill);

#endif