/* record.c -- parse one "name score" line */
#include <stdio.h>
#include <string.h>
#include "record.h"

int parse_record(char *line, struct record *r)
{
    char *sp = strchr(line, ' ');

    *sp = '\0';
    snprintf(r->name, NAME_LEN, "%s", line);
    if (sscanf(sp + 1, "%d", &r->score) != 1)
        return 0;
    return 1;
}
