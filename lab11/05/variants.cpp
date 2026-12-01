#include <iostream>
int x[100010001];
int foo() {
    return x[100010000];
}
int foo_static() {
    static int x[100010001];
    return x[100010000];
}
int foo_new() {
    int *x = new int[100010001]();
    int r = x[100010000];
    delete[] x;
    return r;
}
int main() {
    std::cout << foo() << " " << foo_static() << " " << foo_new() << std::endl;
    return 0;
}
