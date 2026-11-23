/* peek.c -- calls sum() directly, without going through stats.h */
#include <stdio.h>

int sum(const int a[], int n);  /* declared by hand: sum is not in stats.h */

int main(void)
{
    int a[] = {1, 2, 3};

    printf("sum = %d\n", sum(a, 3));
    return 0;
}
