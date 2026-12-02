/* player.c -- parse, average, and compare players */
#include <stdio.h>
#include <string.h>
#include "player.h"

int player_parse(const char *line, struct player *p)
{
    if (sscanf(line, "%15s %d %d %d", p->name,
               &p->points[0], &p->points[1], &p->points[2]) != 4)
        return 0;
    for (int i = 0; i < ROUNDS; i++)
        if (p->points[i] < 0 || p->points[i] > 100)
            return 0;
    p->avg = player_average(p);
    return 1;
}

double player_average(const struct player *p)
{
    int total = 0;

    for (int i = 0; i < ROUNDS; i++)
        total += p->points[i];
    return (double) total / ROUNDS;
}

int player_cmp(const struct player *a, const struct player *b)
{
    if (a->avg > b->avg)
        return -1;
    if (a->avg < b->avg)
        return 1;
    return strcmp(a->name, b->name);
}
