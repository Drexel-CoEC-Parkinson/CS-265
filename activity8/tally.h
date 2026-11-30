/* tally.h -- interface for a running count, total, and best score */
#ifndef TALLY_H
#define TALLY_H

#include "record.h"

struct tally {
    int count;
    int total;
    struct record best;
};

void tally_init(struct tally *t);
void tally_add(struct tally *t, const struct record *r);
void tally_print(const struct tally *t);

#endif
