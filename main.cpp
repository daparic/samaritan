#include <iostream>

#define FUNC std::cout << "[" << __FUNCTION__ << "]" << std::endl;

extern "C" void csnippet1();

#if 0
void cppsnippet1()
{
    const int x = 123;
    int* y = &x;
    *y = 69;
    std::cout << "x = " << x << std::endl;
}
#endif

void cppsnippet2()
{
    FUNC 
    const int x = 123;
    int* y = (int*)&x;
    *y = 69;

    if (x == 123) std::cout << "merry xmas!\n";
    if (*y == 69) std::cout << "happy new year\n";

    std::cout << "address of x: " << &x << std::endl;
    std::cout << "address of y: " << y << std::endl; // These will be the same!

    std::cout << "x = " << x << std::endl;
}

/*
WARNING

While const_cast allows the code to compile, modifying a variable that was 
originally declared as const (like x in this snippet) results in undefined 
behavior. You might see x change, or you might see it remain as 123 (due to 
compiler optimizations), or the program might crash if the constant is stored 
in read-only memory. */
void cppsnippet2_1()
{
    FUNC 
    const int x = 123;
    int* y = const_cast<int*>(&x);
    *y = 69;

    if (x == 123) std::cout << "merry xmas!\n";
    if (*y == 69) std::cout << "happy new year\n";

    std::cout << "address of x: " << &x << std::endl;
    std::cout << "address of y: " << y << std::endl; // These will be the same!
                                                     
    std::cout << "x = " << x << std::endl;
}

int main(int argc, char* argv[]) 
{
    csnippet1();
    cppsnippet2();
    cppsnippet2_1();
    return argc;
}
