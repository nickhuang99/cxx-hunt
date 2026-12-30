#include <utility>
#include <array>
#include <iostream>

constexpr int swapped_arrays() {
    int a[3] = {1,2,3};
    int b[3] = {4,5,6};
    using std::swap;
    swap(a, b);                 // std::swap on arrays: constexpr since P0879R0
    return a[0] * 100 + a[2] * 10 + b[0];
}
static_assert(swapped_arrays() == 461);

constexpr int swapped_array_obj() {
    std::array<int,3> x{7,8,9}, y{1,0,0};
    swap(x, y);
    return x[0] + y[2];
}
static_assert(swapped_array_obj() == 1 + 9);

constexpr int swap_lref() {
    int a = 3, b = 4;
    std::swap(a, b);
    return a * 10 + b;
}
static_assert(swap_lref() == 43);

int main() {
    std::cout << swapped_arrays() << " " << swapped_array_obj() << " " << swap_lref() << "\n";
    return 0;
}
