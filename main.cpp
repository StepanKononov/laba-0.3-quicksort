#include "sort.hpp"

#include <iostream>

int main() {
    int a[] = {7, 2, 5, 2, 1};
    sort(a, a + 5, [](int x, int y) { return x < y; });
    for (int x : a) {
        std::cout << x << ' ';
    }
    std::cout << '\n';
}
