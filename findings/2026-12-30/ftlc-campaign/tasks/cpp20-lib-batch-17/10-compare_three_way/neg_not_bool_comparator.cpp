// neg: std::compare_three_way is NOT usable as a bool-returning comparator (strict weak ordering)
#include <compare>
#include <vector>
#include <algorithm>
int main() { std::vector<int> v{3,1,2}; std::sort(v.begin(), v.end(), std::compare_three_way{}); return 0; }
