/* scores.c -- quiz-score summary, all in one file */
#include <stdio.h>

struct summary {
    int lo;
    int hi;
    double mean;
};

int sum(const int a[], int n)
{
    int total = 0;

    for (int i = 0; i < n; i++)
        total += a[i];
    return total;
}

struct summary summarize(const int a[], int n)
{
    struct summary s;

    s.lo = a[0];
    s.hi = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] < s.lo)
            s.lo = a[i];
        if (a[i] > s.hi)
            s.hi = a[i];
    }
    s.mean = (double) sum(a, n) / n;
    return s;
}

int main(void)
{
    int quiz[] = {18, 25, 21, 9, 24, 22};
    int n = sizeof quiz / sizeof quiz[0];
    struct summary s = summarize(quiz, n);

    printf("%d scores: low %d, high %d, mean %.2f\n", n, s.lo, s.hi, s.mean);
    return 0;
}
