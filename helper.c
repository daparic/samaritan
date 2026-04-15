#include <stdio.h>

void csnippet1()
{
    const int x = 123;
    int* y = &x;
    *y = 69;
    printf("x = %d\n", x);
}
