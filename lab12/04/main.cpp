#include <iostream>
#include "box.hpp"
box b(11, 11, 11);
int main() {
    box a(11, 11, 11);
    box* c = new box(11, 11, 11);
   std::cout << sizeof(a) << std::endl;
   a.addr();
   b.addr();
   c->addr();
   delete c;

	
    
}