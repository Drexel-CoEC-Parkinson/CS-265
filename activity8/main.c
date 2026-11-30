/* main.c -- read "name score" lines from a file and summarize them */
#include <stdio.h>
#include "record.h"
#include "tally.h"

int main(int argc, char *argv[])
{
    char line[128];
    int lineno = 0;
    struct record rec;
    struct tally t;
    FILE *in;

    if (argc != 2) {
        fprintf(stderr, "usage: best FILE\n");
        return 2;
    }
    in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "best: cannot open %s\n", argv[1]);
        return 1;
    }

    tally_init(&t);
    while (fgets(line, sizeof line, in) != NULL) {
        lineno++;
        if (!parse_record(line, &rec)) {
            fprintf(stderr, "best: line %d: skipped\n", lineno);
            continue;
        }
        tally_add(&t, &rec);
    }
    fclose(in);

    tally_print(&t);
    return 0;
}
