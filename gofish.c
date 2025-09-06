#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "gofish.h"
#include "player.h"
#include "deck.h"
#include  "card.h"

struct deck deck_instance; // Global deck instance



// Function to print player's hand
void print_hand(struct player* target) {
    struct hand* current_card = target->card_list;
    while (current_card != NULL) {
        printf("%s%c ", current_card->top.rank, current_card->top.suit);  // Print rank and suit
        current_card = current_card->next;
    }
    printf("\n");
}

// Function to print player's books
void print_books(struct player* target) {
    printf("Player's Book - ");
    for (int i = 0; i < 7; i++) {
        if (target->book[i] != 0) {
            printf("%c ", target->book[i]);
        }
    }
    printf("\n");
}

// Main game loop
void game_play() {
    reset_player(&user);
    reset_player(&computer);
    initialize_deck(deck_instance.list);
    printf("Welcome to Go Fish!\n");
    printf("Shuffling deck...\n");
    shuffle();
    // Deal exactly 7 cards to each player
    int user_cards_dealt = deal_player_cards(&user);
    int computer_cards_dealt = deal_player_cards(&computer);

    if (user_cards_dealt != 7 || computer_cards_dealt != 7) {
        printf("Error: Could not deal 7 cards to each player.\n");
        return; // Exit or handle the error if there aren't enough cards
    }

    while (!game_over(&user) && !game_over(&computer)) {
        // Display current state
        printf("\nPlayer 1's Hand - ");
        print_hand(&user);
        printf("Player 1's Book - ");
        print_books(&user);
        printf("Player 2's Book - ");
        print_books(&computer);

        // Player 1's turn
        printf("Player 1's turn, enter a Rank: ");
        char user_rank = user_play(&user);
        int cards_transferred = transfer_cards(&computer, &user, user_rank);
        if (cards_transferred == 0) {
            printf("Player 2 has no %c's\n", user_rank);
            printf("Go Fish, Player 1 draws a card\n");
            struct card* drawn_card = next_card();
            if (drawn_card) {
                add_card(&user, drawn_card);
                printf("Player 1 drew %s%c\n", drawn_card->rank, drawn_card->suit); // Show drawn card
            }
        } else {
            printf("Player 2 has %d card(s) of rank %c\n", cards_transferred, user_rank);
        }

        char new_book = check_add_book(&user);
        if (new_book != 0) {
            printf("Player 1 books %c\n", new_book);
        }

        // Check if Player 1 has won
        if (game_over(&user)) {
            printf("Player 1 Wins!\n");
            break;
        }

        // Player 2's turn
        printf("Player 2's turn\n");
        char computer_rank = computer_play(&computer);
        printf("Player 2 asks for %c\n", computer_rank);
        
        // Check if Player 1 has the card(s)
        if (search(&user, computer_rank)) {
            cards_transferred = transfer_cards(&user, &computer, computer_rank);
            printf("Player 1 has %d card(s) of rank %c\n", cards_transferred, computer_rank);
        } else {
            printf("Player 1 has no %c's\n", computer_rank);
            printf("Go Fish, Player 2 draws a card\n");
            struct card* drawn_card = next_card();
            if (drawn_card) {
                add_card(&computer, drawn_card);
                //printf("Player 2 drew %s%c\n", drawn_card->rank, drawn_card->suit); // Show drawn card
            }
        }

        new_book = check_add_book(&computer);
        if (new_book != 0) {
            printf("Player 2 books %c\n", new_book);
        }

        // Check if Player 2 has won
        if (game_over(&computer)) {
            printf("Player 2 Wins!\n");
            break;
        }
    }
    printf("Game Over!\n");
}


// Main function
int main() {
    char choice;

    do {
        // Call function to start a new game
        game_play();

        // Prompt user to play again
        printf("Do you want to play again [Y/N]: ");
        scanf(" %c", &choice);
        choice = toupper(choice); // Convert input to uppercase for simplicity

        if (choice != 'Y' && choice != 'N') {
            printf("Invalid input. Please enter Y or N.\n");
        }

    } while (choice != 'N');

    printf("Exiting\n");
    return 0;
}