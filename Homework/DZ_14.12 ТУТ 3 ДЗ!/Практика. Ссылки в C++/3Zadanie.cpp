#include <iostream>

void exchange(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
}

int main() {
    int left, right;
    std::cin >> left >> right;
    exchange(left, right);
    std::cout << left << " " << right << "\n";
    return 0;
}

