#include <iostream>
#include "box.hpp"

int main(){
   box a(11, 11, 11);
   std::cout << sizeof(a) << std::endl;
   return 0; 
}