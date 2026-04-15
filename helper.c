#include <stdio.h>
#define FUNC printf("[%s]\n",__FUNCTION__);

void csnippet1()
{
    FUNC
    const int x = 123;
    int* y = &x;
    *y = 69;

    if (x == 123) printf("merry xmas1\n");
    if (*y == 69) printf("happy new year\n");

    printf("address of x = %p\n", &x);
    printf("address of y = %p\n", y);

    printf("x = %d\n", x);
}
