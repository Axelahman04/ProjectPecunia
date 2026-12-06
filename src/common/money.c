/*
Keep track of balance and all transactions
*/

static int balance = 1000; //Starting balance

const int bet_values[] = {10, 25, 50, 100, 250, 500, 1000}; //Possible bet amounts


/*
Author: Axel Åhman
Gets balance
*/
int get_balance(){
    return balance;
}

/*
Author: Axel Åhman
Sees if the player can "afford" a value
*/
int can_afford(int amount) {
    if(amount > 0 && balance-amount >= 0)
        return 1;
    return 0;
}

/*
Author: Axel Åhman
Takes away the bet from balance
*/
int withdraw_bet(int bet_amount) {
    if(can_afford(bet_amount)) {
       balance -= bet_amount;
        return 1; 
    }
    return 0;
}

/*
Author: Axel Åhman
Adds winnings to balance
*/
void payout(int winnings) {
    if(winnings > 0)
        balance += winnings;
}

