#include <iostream>

int main() {
    int readings[5]{};
    for (int i = 0; i < 5; i++) {
        std::cin >> readings[i];
    }

    int pos, value;
    std::cin >> pos >> value;

    int* p = readings;
    if (pos >= 1 && pos <= 5) {
        p = &readings[pos - 1];
        *p = value;
    } else {
        std::cout << "Invalid" << std::endl;
    }

    for (int i = 0; i < 5; i++) {
        std::cout << readings[i] << " ";
    }
    std::cout << std::endl;
}

