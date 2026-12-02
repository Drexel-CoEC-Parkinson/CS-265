/* player.h -- interface for one player on the ladder */
#ifndef PLAYER_H
#define PLAYER_H

#define NAME_LEN 16      /* room for 15 characters plus '\0' */
#define ROUNDS   3       /* every player plays three rounds */
#define QUALIFY  70.0    /* average needed to qualify for the finals */

struct player {
    char name[NAME_LEN];
    int points[ROUNDS];
    double avg;
};

/* Parse "name p1 p2 p3" from line into *p and set p->avg.
   Return 1 on success, 0 if the line is bad. */
int player_parse(const char *line, struct player *p);

/* Return the average of p's points over ROUNDS rounds. */
double player_average(const struct player *p);

/* Compare two players for ranking. Return a negative number if a ranks
   above b and a positive number if b ranks above a. A higher average ranks
   higher; for equal averages, the name that comes first in strcmp order
   ranks higher. */
int player_cmp(const struct player *a, const struct player *b);

#endif
