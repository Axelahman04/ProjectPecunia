#include "deck.h"
#include "common.h"

int card_color(Card* card) {
    switch(card->suit) {
        case 0: 
            return 1;
        case 1:
            return 0;
        case 2:
            return 0;
        case 3:
            return 1;
    }
    return -1;
}

void generate_standard_cards(Card* start_location) {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int value = 2; value <= 14; value++) {
            start_location[index].value = value;
            start_location[index].suit = suit;
            start_location[index].hidden = 0;

            index++;
        };
    };
}


void deck_init(Deck* deck, int amount) {
    deck->deck_amount = clamp(amount, 1, MAX_DECKS);
    deck->pointer = 0;

    for (int i = 0; i < amount; i++) {
        Card* insertion_point = &deck->cards[i * 52]; 
        
        generate_standard_cards(insertion_point);   
    }
}

void shuffle_deck(Deck* deck) {
    int total_cards = 52 * deck->deck_amount;
    deck->pointer = 0;
    for (int i = total_cards - 1; i >= 1; i--){
        int j = my_rand() % (i + 1);

        Card temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

Card next_card(Deck* deck) {
    Card top_card = deck->cards[deck->pointer];
    deck->pointer++;

    return top_card;
}

int deck_contains(Card *deck, int size, int value) {    
    for (int i = 0; i < size; i++) {
        if (deck[i].value == value)
            return 1;
    }
    return 0;
}