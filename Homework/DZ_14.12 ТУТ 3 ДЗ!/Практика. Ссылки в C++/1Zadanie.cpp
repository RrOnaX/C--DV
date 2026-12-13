#include <iostream>

int main() {
    int energy, delta;
    std::cin >> energy >> delta;
    int& service = energy;
    const int& display = energy;
    service = service + delta;
    std::cout << energy << " " << display << "\n";
    return 0;
}
