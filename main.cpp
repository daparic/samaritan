#include <stdio.h>

void csnippet1();

void cppsnippet1()
{
    const int x = 123;
    int* y = &x;
    *y = 69;
    printf("x = %d\n", x);
}

int main(int argc, char* argv[]) 
{
    return argc;
}
