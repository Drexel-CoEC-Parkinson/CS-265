/* main.c -- read a ladder file, rank the players, print the top 5 */
#include <stdio.h>
#include "board.h"
#include "player.h"

#define MAX_PLAYERS 50000
#define TOP 5

int main(int argc, char *argv[])
{
    char line[128];
    int lineno = 0;
    struct player p = {0};      /* every byte starts at zero */
    struct board b;
    FILE *in;

    if (argc != 2) {
        fprintf(stderr, "usage: ladder FILE\n");
        return 2;
    }
    in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "ladder: cannot open %s\n", argv[1]);
        return 1;
    }
    if (!board_init(&b, MAX_PLAYERS)) {
        fprintf(stderr, "ladder: out of memory\n");
        fclose(in);
        return 1;
    }

    while (fgets(line, sizeof line, in) != NULL) {
        lineno++;
        if (!player_parse(line, &p)) {
            fprintf(stderr, "ladder: line %d: skipped\n", lineno);
            continue;
        }
        if (!board_add(&b, &p)) {
            fprintf(stderr, "ladder: board full at %d players\n", b.count);
            break;
        }
    }
    fclose(in);

    board_sort(&b);
    printf("Qualifying average: %.1f\n", QUALIFY);
    board_print(&b, TOP);
    board_free(&b);
    return 0;
}
