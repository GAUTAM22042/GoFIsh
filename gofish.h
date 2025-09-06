#include "player.h"
#include "deck.h"

#ifndef GOFISH_H
#define GOFISH_H

/*
   Define any prototype functions
   for gofish.h here.
*/
void print_hand(struct player* target);
void print_books(struct player* target);
void game_play();
int count_books(struct player* target);

#endif
