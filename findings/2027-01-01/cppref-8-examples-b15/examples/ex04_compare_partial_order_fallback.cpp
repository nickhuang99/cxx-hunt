#include <compare>
#include <iostream>

struct Int
{
    int v;
    // no operator<=> and no operator< : compare_partial_order_fallback uses == and <
    friend bool operator==(Int a, Int b) { return a.v == b.v; }
    friend bool operator<(Int a, Int b) { return a.v < b.v; }
};

int main()
{
    std::cout << std::boolalpha
              << "(1 <=> 2) < 0: " << (std::compare_partial_order_fallback(Int{1}, Int{2}) < 0) << '\n'
              << "(2 <=> 2) == 0: " << (std::compare_partial_order_fallback(Int{2}, Int{2}) == 0) << '\n'
              << "(3 <=> 2) > 0: " << (std::compare_partial_order_fallback(Int{3}, Int{2}) > 0) << '\n';
}
