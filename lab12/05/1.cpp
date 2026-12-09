#include <iostream>

int main() {
    int a = 10, b = 20;
    int *x = &a, *y = &b;

    *x = *y;
    std::cout << a << ", " << b << std::endl;

    a = 10;
    b = 20;

    x = y;
    std::cout << a << ", " << b << std::endl;

    return 0;
}
