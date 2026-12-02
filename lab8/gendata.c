/* gendata.c -- print N made-up ladder lines: "name p1 p2 p3" */
#include <stdio.h>
#include <stdlib.h>

/* A tiny random-number generator, so every computer prints the same data. */
static unsigned long seed = 265;

static int next_rand(int limit)
{
    seed = (seed * 1103515245UL + 12345UL) % 2147483648UL;
    return (int) (seed / 65536 % (unsigned long) limit);
}

int main(int argc, char *argv[])
{
    int n;

    if (argc != 2 || sscanf(argv[1], "%d", &n) != 1 || n < 1 || n > 99999) {
        fprintf(stderr, "usage: gendata N   (N from 1 to 99999)\n");
        return 2;
    }
    for (int i = 0; i < n; i++) {
        char a = 'a' + next_rand(26);
        char b = 'a' + next_rand(26);
        char c = 'a' + next_rand(26);
        int p1 = next_rand(101);
        int p2 = next_rand(101);
        int p3 = next_rand(101);

        printf("%c%c%c%05d %d %d %d\n", a, b, c, i, p1, p2, p3);
    }
    return 0;
}
