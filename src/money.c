/*
Keep track of balance and all transactions
*/

static int balance = 1000; //Starting balance

const int bet_values[] = {10, 25, 50, 100, 250, 500, 1000}; //Possible bet amounts

int get_balance(){
    return balance;
}

int can_afford(int amount) {
    if(amount > 0 && balance-amount >= 0)
        return 1;
    return 0;
}

int withdraw_bet(int bet_amount) {
    if(can_afford(bet_amount)) {
       balance -= bet_amount;
        return 1; 
    }
    return 0;
}

void payout(int winnings) {
    if(winnings > 0)
        balance += winnings;
}

