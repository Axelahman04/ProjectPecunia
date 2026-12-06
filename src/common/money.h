#ifndef MONEY_H
#define MONEY_H

#define BET_VALUES_COUNT 7 //Num of possible bet values
extern const int bet_values[BET_VALUES_COUNT]; //Bet values

int get_balance();

int can_afford(int amount);

int withdraw_bet(int bet_amount);

void payout(int winnings);

#endif