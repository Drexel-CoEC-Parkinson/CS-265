/* twice.c -- includes stats.h twice, as happens when one header includes another */
#include "stats.h"
#include "stats.h"

int main(void)
{
    return 0;
}
