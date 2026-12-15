#include <cstddef>
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> values{1, 2, 3, 4, 5};
    long long cpp_sum = 0;
    for (int value : values) {
        cpp_sum += value;
    }

    const int c_array[] = {1, 2, 3, 4, 5};
    long long c_sum = 0;
    for (std::size_t i = 0; i < sizeof(c_array) / sizeof(c_array[0]); ++i) {
        c_sum += c_array[i];
    }

    std::cout << "[cpp] range-based for sum=" << cpp_sum << '\n';
    std::cout << "[cpp] C-style for sum=" << c_sum << '\n';
    return cpp_sum == c_sum ? 0 : 1;
}
