#ifndef MONEY_H
#define MONEY_H

int get_balance();

int can_afford(int amount);

int withdraw_bet(int bet_amount);

void payout(int winnings);

#endif