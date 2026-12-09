#include <iostream>
#include "box.hpp"

int main() {
    box* x = new box(10, 8, 5);
    box* y = new box(4, 3, 2);

    std::cout << x->volume() << std::endl;
    std::cout << y->volume() << std::endl;

    std::cout << x->surface() << std::endl;
    std::cout << y->surface() << std::endl;

    delete x;
    delete y;

    return 0;
}
