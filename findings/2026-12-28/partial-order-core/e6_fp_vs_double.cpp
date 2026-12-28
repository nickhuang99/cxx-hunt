#include <compare>
#include <iostream>
#include <limits>
#include <type_traits>
int main(){
 std::cout<<std::boolalpha;
 int big = 16777217;
 float f = 16777216.0f;   // float: 16777216 is exact; 16777217 rounds to 16777216
 double d = 16777216.0;
 std::cout << "decltype(big <=> f) partial_ordering: " << std::is_same_v<decltype(big <=> f), std::partial_ordering> << '\n'
           << "big <=> f == 0  : " << ((big <=> f) == 0) << '\n'
           << "big <=> d == 0  : " << ((big <=> d) == 0) << '\n'
           << "(float)big == f : " << ((float)big == f) << '\n'
           << "big == f (two-way) : " << (big == f) << '\n';
 float nan = std::numeric_limits<float>::quiet_NaN();
 std::cout << "nan <=> 1.0f unordered: " << ((nan <=> 1.0f) == std::partial_ordering::unordered) << '\n';
}
