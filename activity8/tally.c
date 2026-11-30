/* tally.c -- running count, total, and best score */
#include <stdio.h>
#include "tally.h"

void tally_init(struct tally *t)
{
    t->count = 0;
    t->total = 0;
    t->best.name[0] = '\0';
    t->best.score = 0;
}

void tally_add(struct tally *t, const struct record *r)
{
    if (t->count == 0 || r->score > t->best.score)
        t->best = *r;
    t->count++;
    t->total += r->score;
}

void tally_print(const struct tally *t)
{
    if (t->count == 0) {
        printf("no scores\n");
        return;
    }
    printf("%d scores, mean %.2f, best %s (%d)\n", t->count,
           (double) t->total / t->count, t->best.name, t->best.score);
}
