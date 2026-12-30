// neg: a type with only operator< is NOT three_way_comparable
#include <compare>
#include <concepts>
#include <iostream>
struct L { int v; bool operator<(const L& o) const { return v < o.v; } };
int main() { std::cout << std::three_way_comparable<L> << "\n"; return 0; }

