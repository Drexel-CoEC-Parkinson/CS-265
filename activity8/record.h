/* record.h -- interface for one "name score" line */
#ifndef RECORD_H
#define RECORD_H

#define NAME_LEN 32

struct record {
    char name[NAME_LEN];
    int score;
};

/* Parse "name score" from line into *r. Return 1 on success, 0 if bad. */
int parse_record(char *line, struct record *r);

#endif
