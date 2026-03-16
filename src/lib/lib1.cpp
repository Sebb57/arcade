#include <iostream>

void __attribute__((constructor)) ctor()
{
    std::cout << "[lib1] loading lib1" << std::endl;
}

void __attribute__((destructor)) dtor()
{
    std::cout << "[lib1] closing lib1" << std::endl;
}

extern "C" {
    int myEntryPoint()
    {
        return 0;
    }
}
