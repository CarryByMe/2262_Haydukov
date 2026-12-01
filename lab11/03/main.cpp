#include <iostream>
#include <vector>

void dosome_1(const std::vector<int> &V) {
    int s = 0;
    for (auto x : V)
    {
    s += x;
    x+=1;
}
    std::cout << s << " " << &V[0] << std::endl;
}

void dosome_2(std::vector<int> &V) {
    int s = 0;
    for (auto &x : V)
    {
    s += x;
    x+=1;
}
    std::cout << s << " " << &V[0] << std::endl;
}

void dosome_3(const std::vector<int> V) {
    int s = 0;
    for (auto x : V)
    {
    s += x;
    x+=1;
}
    std::cout << s << " " << &V[0] << std::endl;
}

void dosome_4(std::vector<int> V) {
    int s = 0;
    for (auto &x : V)
    {
    s += x;
    x+=1;
}

}

int main() {
    std::vector<int> V = {1, 2, 3};

    dosome_1(V);
    dosome_2(V);
    dosome_3(V);
    dosome_4(V);

    const std::vector<int> const_V = {1, 2, 3};
    dosome_1(const_V);
    dosome_3(const_V);
    dosome_4(const_V);

    dosome_1({1, 2, 3});
    dosome_3({1, 2, 3});
    dosome_4({1, 2, 3});

    return 0;
}
