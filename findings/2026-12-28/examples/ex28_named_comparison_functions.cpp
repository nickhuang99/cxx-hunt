#include <compare>
#include <iostream>

int main()
{
    // std::is_eq / is_neq / is_lt / is_gt / is_lteq / is_gteq turn a
    // three-way comparison result into a bool.
    std::cout << std::boolalpha;
    std::cout << "is_lt(1 <=> 2) = " << std::is_lt(1 <=> 2) << '\n'
              << "is_eq(2 <=> 2) = " << std::is_eq(2 <=> 2) << '\n'
              << "is_gt(3 <=> 2) = " << std::is_gt(3 <=> 2) << '\n'
              << "is_neq(1 <=> 2) = " << std::is_neq(1 <=> 2) << '\n';
    // partial ordering cannot answer is_gt for unordered values
    std::cout << "is_gt(NaN <=> 1.0) = " << std::is_gt(0.0 / 0.0 <=> 1.0) << '\n'
              << "is_eq(NaN <=> NaN) = " << std::is_eq(0.0 / 0.0 <=> 0.0 / 0.0) << '\n';
}
