/* board.h -- interface for the ladder: a list of players, ranked */
#ifndef BOARD_H
#define BOARD_H

#include "player.h"

struct board {
    struct player *players;    /* array from malloc */
    int count;                 /* players stored so far */
    int cap;                   /* room in the array */
};

/* Get room for cap players. Return 1 on success, 0 if malloc fails. */
int board_init(struct board *b, int cap);

/* Add a copy of *p. Return 1 on success, 0 if the board is full. */
int board_add(struct board *b, const struct player *p);

/* Sort the players from highest rank to lowest (see player_cmp). */
void board_sort(struct board *b);

/* Print the top players and how many qualify. */
void board_print(const struct board *b, int top);

/* Give back the memory from board_init. */
void board_free(struct board *b);

#endif
