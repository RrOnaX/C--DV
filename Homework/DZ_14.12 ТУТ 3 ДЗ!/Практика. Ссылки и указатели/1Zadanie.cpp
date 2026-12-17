#include <iostream>

int main() {
    int light, delta;
    std::cin >> light >> delta;

    int& control = light;
    const int& display = light;

    std::cout << light << " " << display << std::endl;
    control += delta;
    std::cout << light << " " << display << std::endl;
}
