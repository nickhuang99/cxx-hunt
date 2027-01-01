#include <compare>
#include <iostream>

struct Int
{
    int v;
    friend bool operator==(Int a, Int b) { return a.v == b.v; }
    friend bool operator<(Int a, Int b) { return a.v < b.v; }
};

int main()
{
    // with only == and <, compare_strong_order_fallback yields strong_ordering
    std::strong_ordering o = std::compare_strong_order_fallback(Int{5}, Int{3});
    std::cout << std::boolalpha
              << "5 vs 3: o == strong_ordering::greater: " << (o == std::strong_ordering::greater) << '\n'
              << "5 vs 5: equal: "
              << (std::compare_strong_order_fallback(Int{5}, Int{5}) == std::strong_ordering::equal) << '\n';
}
