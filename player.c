#include "player.h"
#include <stdio.h>
#include <string.h>
/*
 * Instance Variables: user, computer   
 * ----------------------------------
 *  
 *  We only support 2 users: a human and a computer
 */
struct player user;
struct player computer;

/*
 * Function: add_card
 * -------------------
 *  Add a new card to the player's hand. 
 *
 *  target: the target player
 *  new_card: pointer to the new card to add
 *
 *  returns: return 0 if no error, non-zero otherwise
 */
int add_card(struct player* target, struct card* new_card){
    if(target -> hand_size == 0){
        target -> card_list = (struct hand*)malloc(sizeof(struct hand));
        target -> card_list -> top = *new_card;
        target -> card_list -> next = NULL;
        target -> hand_size++;
        return 0;
    }
    struct hand* temp = target -> card_list;
    while(temp -> next != NULL){
        temp = temp -> next;
    }
    temp -> next = (struct hand*)malloc(sizeof(struct hand));
    temp -> next -> top = *new_card;
    temp -> next -> next = NULL;
    target -> hand_size++;
    return 0;
}

/*
 * Function: remove_card
 * ---------------------
 *  Remove a card from the player's hand. 
 *
 *  target: the target player
 *  old_card: pointer to the old card to remove
 *
 *  returns: return 0 if no error, non-zero otherwise
 */
int remove_card(struct player* target, struct card* old_card){
    if (target -> hand_size == 0){
        return 1;
    }
    struct hand* temp = target -> card_list;
    if (temp -> top.rank == old_card -> rank && temp -> top.suit == old_card -> suit){
        target -> card_list = temp -> next;
        free(temp);
        target -> hand_size--;
        return 0;
    }
    while(temp -> next != NULL){
        if (temp -> next -> top.rank == old_card -> rank && temp -> next -> top.suit == old_card -> suit){
            struct hand* temp2 = temp -> next;
            temp -> next = temp2 -> next;
            free(temp2);
            target -> hand_size--;
            return 0;
        }
        temp = temp -> next;
    }
    return 1;
}

/*
 * Function: check_add_book
 * ------------------------
 *  Check if a player has all 4 cards of the same rank.
 *  If so, remove those cards from the hand, and add the rank to the book.
 *  Returns after finding one matching set of 4, so should be called after adding each a new card.
 * 
 *  target: pointer to the player to check
 *  
 *  Return: a char that indicates the book that was added; return 0 if no book added.
 */
char check_add_book(struct player* target) {
    int i, j;
    int rank_count[13] = {0};  // Array to store count of each rank (13 ranks in a deck)
    struct hand* current_card = target->card_list;
    
    // Count the number of cards of each rank in the player's hand
    while (current_card != NULL) {
        int rank_value = current_card->top.rank[0] - '0';  // Convert rank character to an integer
        if (rank_value >= 2 && rank_value <= 9) {  // Handle ranks 2-9
            rank_count[rank_value - 2]++;  // Subtract 2 to map rank '2' to index 0
        } else if (current_card->top.rank[0] == 'A') {
            rank_count[12]++;  // Aces go to index 12
        } else if (current_card->top.rank[0] == 'J') {
            rank_count[9]++;  // Jacks go to index 9
        } else if (current_card->top.rank[0] == 'Q') {
            rank_count[10]++;  // Queens go to index 10
        } else if (current_card->top.rank[0] == 'K') {
            rank_count[11]++;  // Kings go to index 11
        }
        current_card = current_card->next;
    }

    // Check if there are four cards of the same rank
    for (i = 0; i < 13; i++) {
        if (rank_count[i] == 4) {  // We found 4 cards of the same rank
            // Remove the cards of this rank from the player's hand
            struct hand** card_ptr = &(target->card_list);
            while (*card_ptr != NULL) {
                int card_rank_value = (*card_ptr)->top.rank[0] - '0';
                if ((card_rank_value - 2 == i) ||  // Rank 2-9 match
                    ((*card_ptr)->top.rank[0] == 'A' && i == 12) ||
                    ((*card_ptr)->top.rank[0] == 'J' && i == 9) ||
                    ((*card_ptr)->top.rank[0] == 'Q' && i == 10) ||
                    ((*card_ptr)->top.rank[0] == 'K' && i == 11)) {
                    // Remove this card from the hand
                    struct hand* temp = *card_ptr;
                    *card_ptr = (*card_ptr)->next;
                    free(temp);
                } else {
                    card_ptr = &((*card_ptr)->next);
                }
            }

            // Add the rank to the player's book
            for (j = 0; j < 7; j++) {  // Declare `j` in this scope
                if (target->book[j] == 0) {
                    if (i < 8) {
                        target->book[j] = i + '2';  // For ranks 2-9
                    } else if (i == 9) {
                        target->book[j] = 'J';  // Jack
                    } else if (i == 10) {
                        target->book[j] = 'Q';  // Queen
                    } else if (i == 11) {
                        target->book[j] = 'K';  // King
                    } else if (i == 12) {
                        target->book[j] = 'A';  // Ace
                    }
                    printf("Player %s books %c\n", (target == &user) ? "1" : "2", target->book[j]);
                    return target->book[j]; // Return the rank that was added to the book
                }
            }
             
        }
    }
    return 0;  // Return 0 if no book was added
}




/*
 * Function: search
 * ----------------
 *  Search a player's hand for a requested rank.
 *  
 *  rank: the rank to search for
 *  target: the player (and their hand) to search
 *
 *  Return: If the player has a card of that rank, return 1, else return 0
 */
int search(struct player* target, char rank){
    struct hand* current_card = target->card_list;  // Start with the first card in hand
    // Traverse the player's hand
    while (current_card != NULL) {
        // Check if the current card's rank matches the requested rank
        if (current_card->top.rank[0] == rank) {  // Assuming rank is stored as a character
            return 1;  // Card found, return 1
        }
        current_card = current_card->next;  // Move to the next card
    }    
    // If no card with the requested rank was found
    return 0;   
}

/*
 * Function: transfer_cards
 * ------------------------
 *   Transfer cards of a given rank from the source player's 
 *   hand to the destination player's hand. Remove transferred
 *   cards from the source player's hand. Add transferred cards
 *   to the destination player's hand.
 *   
 *   src: a pointer to the source player
 *   dest: a pointer to the destination player
 *   rank: the rank to transfer
 *
 *   Return: 0 if no cards found/transferred, <0 if error, otherwise 
 *   return value indicates number of cards transferred
 */   
int transfer_cards(struct player* src, struct player* dest, char rank) {
    struct hand* current_hand = src->card_list;
    struct hand* prev_hand = NULL;
    int count = 0;

    while (current_hand != NULL) {
        if (current_hand->top.rank[0] == rank) {
            // Save the next node before freeing the current one
            struct hand* next_hand = current_hand->next;

            // Update the source's linked list
            if (prev_hand == NULL) {
                src->card_list = next_hand;
            } else {
                prev_hand->next = next_hand;
            }

            // Transfer the card to the destination player's hand
            add_card(dest, &(current_hand->top));
            free(current_hand);
            current_hand = next_hand;
            count++;
        } else {
            // Move to the next card if no transfer occurred
            prev_hand = current_hand;
            current_hand = current_hand->next;
        }
    }

    // Return the number of cards transferred
    return count;
}

/*
 * Function: game_over
 * -------------------
 *   Boolean function to check if a player has 7 books yet
 *   and the game is over
 *
 *   target: the player to check
 *   
 *   Return: 1 if game is over, 0 if game is not over
 */
int count_books(struct player* target){
    int count = 0;
    for(int i = 0; i < 7; i++){
        if(target -> book[i] != 0){
            count++;
        }
    }
    return count;
}
int game_over(struct player* target){
    // for(int i = 0; i <= 7; i++){
    //     if(target -> book[i] == 0 || target -> book[i] == '\0'){
    //         return 0;
    //     }
    // }

    //if the player has 7 books, the game is over
    if(count_books(target) == 7){
        printf("Player %s Wins!\n", (target == &user) ? "1" : "2");
        return 1;
    }
    return 0;
}

/* 
 * Function: reset_player
 * ----------------------
 *
 *   Reset player by free'ing any memory of cards remaining in hand,
 *   and re-initializes the book.  Used when playing a new game.
 * 
 *   target: player to reset
 * 
 *   Return: 0 if no error, and non-zero on error.
 */
int reset_player(struct player* target){
    struct hand* current_hand = target -> card_list;
    struct hand* next_hand;
    while(current_hand != NULL){
        next_hand = current_hand -> next;
        free(current_hand);
        current_hand = next_hand;
    }
    target -> card_list = NULL;
    for(int i = 0; i < 7; i++){
        target -> book[i] = 0;
    }
    target -> hand_size = 0;
    return 0;
}

/* 
 * Function: computer_play
 * -----------------------
 *
 *   Select a rank randomly to play this turn. The player must have at least
 *   one card of the selected rank in their hand.
 *
 *   target: the player's hand to select from
 *
 *   Rank: return a valid selected rank
 */
char computer_play(struct player* target) {
    // Array to store the unique ranks in the computer's hand
    char available_ranks[52]; // Maximum size to ensure space for all cards (though it won't use all)
    int rank_count = 0;

    // Traverse the player's hand and collect all unique ranks
    struct hand* current_card = target->card_list;

    while (current_card != NULL) {
        char current_rank = current_card->top.rank[0]; // Get the rank of the current card
        
        // Check if the rank is already in the available_ranks array
        int already_in_list = 0;
        for (int i = 0; i < rank_count; i++) {
            if (available_ranks[i] == current_rank) {
                already_in_list = 1;
                break;
            }
        }
        
        // If the rank is not in the list, add it
        if (!already_in_list) {
            available_ranks[rank_count] = current_rank;
            rank_count++;
        }
        
        // Move to the next card in the hand
        current_card = current_card->next;
    }

    // If there are no ranks in the hand, return an error (this should not happen in a valid game state)
    if (rank_count == 0) {
        return 0; // This signifies an error or no valid rank to play
    }

    // Randomly select one rank from the available ranks
    int random_index = rand() % rank_count; // Use rand to get a random index
    char selected_rank = available_ranks[random_index]; // Get the rank at the random index

    // Return the selected rank
    return selected_rank;
}

/* 
 * Function: user_play
 * -------------------
 *
 *   Read standard input to get rank user wishes to play.  Must perform error
 *   checking to make sure at least one card in the player's hand is of the 
 *   requested rank.  If not, print out "Error - must have at least one card from rank to play"
 *   and then re-prompt the user.
 *
 *   target: the player's hand to check
 * 
 *   returns: return a valid selected rank
 */
char user_play(struct player* target){
    char rank[3]; // To hold the rank input by the user (e.g., "10", "J", "Q", etc.)
    int is_valid_rank = 0; // Flag to check if the rank is valid

    // Repeat until the user enters a valid rank
    while (!is_valid_rank) {
        // Prompt the user for input
        printf("Enter a rank to play: ");
        scanf("%s", rank); // Get rank input from the user

        // Check if the player has a card of the entered rank in their hand
        struct hand* current_card = target->card_list;
        while (current_card != NULL) {
            // Compare the rank in the user's hand with the entered rank
            if (strcmp(current_card->top.rank, rank) == 0) {
                is_valid_rank = 1; // The rank is valid
                break; // Exit the loop once a valid rank is found
            }
            current_card = current_card->next; // Move to the next card in the hand
        }

        // If no card with the entered rank was found, display an error message
        if (!is_valid_rank) {
            printf("Error - must have at least one card from rank to play.\n");
        }
    }

    // Return the valid rank
    return rank[0]; // Return the first character of the rank (this can be adjusted for more complex rank representations)    
}