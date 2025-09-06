#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "deck.h"

// Global deck instance
struct deck deck_instance;

// Function to initialize the deck
void initialize_deck(struct card deck[]) {
    char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    char suits[] = {'C', 'D', 'H', 'S'};  // Clubs, Diamonds, Hearts, Spades

    int index = 0;
    for (int i = 0; i < 13; i++) {  // 13 ranks
        for (int j = 0; j < 4; j++) {  // 4 suits
            deck[index].rank[0] = ranks[i];
            deck[index].rank[1] = '\0';  // Make sure it's a string (null-terminated)
            deck[index].suit = suits[j];
            index++;
        }
    }
    deck_instance.top_card = 0;
    printf("Deck initialized with 52 cards.\n");
}
// Function to shuffle the deck
int shuffle() {
    if (deck_instance.list == NULL) {
        printf("Deck is not initialized.\n");
        return -1;  // Error code for uninitialized deck
    }

    for (int i = 0; i < 52; i++) {
        int j = i + rand() % (52 - i);
        struct card temp = deck_instance.list[i];
        deck_instance.list[i] = deck_instance.list[j];
        deck_instance.list[j] = temp;
    }

    //printf("Deck after shuffling:\n");
    for (int i = 0; i < 52; i++) {
        //printf("%s%c ", deck_instance.list[i].rank, deck_instance.list[i].suit);
    }
    //printf("\n");
    return 0;
}


int deal_player_cards(struct player* target) {
    int cards_dealt = 0;

    for (int i = 0; i < 7; i++) {
        struct card* drawn_card = next_card();
        if (drawn_card != NULL) {
            add_card(target, drawn_card);
            cards_dealt++;
        } else {
            printf("Error: Not enough cards in the deck to deal.\n");
            break;
        }
    }
    
    return cards_dealt;
}

// Function to get the next card from the deck
struct card* next_card() {
    if (deck_instance.top_card >= 52) {
        printf("No more cards left in the deck.\n");
        return NULL;  // No cards left
    }
    return &deck_instance.list[deck_instance.top_card++];
}


// Function to get the size of the deck
size_t deck_size() {
    return 52 - deck_instance.top_card;
}