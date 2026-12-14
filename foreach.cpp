#include <iostream>

int main() {
    int values[] = {10, 20, 30, 40};

    for (std::size_t i = 0; i < sizeof(values) / sizeof(values[0]); ++i) {
        std::cout << values[i] << ' ';
    }
    std::cout << '\n';

    for (const auto value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';
    return 0;
}
