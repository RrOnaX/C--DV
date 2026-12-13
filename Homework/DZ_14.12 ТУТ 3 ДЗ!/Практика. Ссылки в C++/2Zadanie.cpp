#include <iostream>

void increase(int x) {
    x = x + 10;
    std::cout << x << "\n";
}

int main() {
    int a;
    std::cin >> a;
    int& alias = a;
    increase(alias);
    std::cout << a << "\n";
    return 0;
}
