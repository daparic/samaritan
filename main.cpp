#include <iostream>

void csnippet1();

void cppsnippet1()
{
    const int x = 123;
    int* y = &x;
    *y = 69;
    std::cout << "x = " << x << std::endl;
}

int main(int argc, char* argv[]) 
{
    return argc;
}
