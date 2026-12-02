/* board.c -- store, rank, and print the players on the ladder */
#include <stdio.h>
#include <stdlib.h>
#include "board.h"

int board_init(struct board *b, int cap)
{
    b->players = malloc(cap * sizeof b->players[0]);
    if (b->players == NULL)
        return 0;
    b->count = 0;
    b->cap = cap;
    return 1;
}

int board_add(struct board *b, const struct player *p)
{
    if (b->count == b->cap)
        return 0;
    b->players[b->count] = *p;
    b->count++;
    return 1;
}

/* Insertion sort: slide each player left until it reaches its place. */
void board_sort(struct board *b)
{
    for (int i = 1; i < b->count; i++) {
        struct player key = b->players[i];
        int j = i - 1;

        while (j > 0 && player_cmp(&b->players[j], &key) > 0) {
            b->players[j + 1] = b->players[j];
            j--;
        }
        b->players[j + 1] = key;
    }
}

void board_print(const struct board *b, int top)
{
    int qualify = 0;

    if (top > b->count)
        top = b->count;
    printf("Top %d of %d players:\n", top, b->count);
    for (int i = 0; i < top; i++)
        printf("%3d. %-15s %6.2f\n", i + 1, b->players[i].name,
               b->players[i].avg);
    for (int i = 0; i < b->count; i++)
        if (b->players[i].avg >= QUALIFY)
            qualify++;
    printf("%d of %d qualify\n", qualify, b->count);
}

void board_free(struct board *b)
{
    free(b->players);
    b->players = NULL;
    b->count = 0;
    b->cap = 0;
}
