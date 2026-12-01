#include <iostream>
#include <vector>

int G1[128] = {0};
int G2[128] = {0};

void foo() {
    static int S1[128] = {0}, S2[128] = {0};
    int l1[128] = {0}, l2[128] = {0};
    int *h1 = new int[128];
    int *h2 = new int[128]{0};

    std::cout << "Global" << " " << &G1[0] << " " << G1 + 128 << " " << &G2[0] << " " << G2 + 128 << std::endl;
    std::cout << "Static" << " " << &S1[0] << " " << S1 + 128 << " " << &S2[0] << " " << S2 + 128 << std::endl;
    std::cout << "Local" << " " << &l1[0] << " " << l1 + 128 << " " << &l2[0] << " " << l2 + 128 << std::endl;
    std::cout << "Heap" << " " << &h1[0] << " " << h1 + 128 << " " << &h2[0] << " " << h2 + 128 << std::endl;

    G1[0]++;
    S1[0]++;
    
    l1[0]++;
    h1[0]++;

    std::cout << G1[0] << " " << S1[0] << " " << l1[0] << " " << h1[0] << std::endl;

    delete[] h1;
    delete[] h2;
}

void bar() {
    foo();
}

int main() {
    foo();
    bar();
    foo();
    return 0;
}
