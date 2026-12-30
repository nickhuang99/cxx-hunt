// P0702R1 Initializer list constructors in class template argument deduction (ISO C++20 [over.match.class.deduct])
#include <cstdio>
#include <vector>
int main() {
    std::vector v1{1, 2, 3};                 // vector<int>
    std::vector v2{v1};                      // copy deduction guide wins -> vector<int> (not vector<vector<int>>)
    std::vector v3{v1, v2};                  // vector<vector<int>>
    static_assert(std::is_same_v<decltype(v1), std::vector<int>>);
    static_assert(std::is_same_v<decltype(v2), std::vector<int>>);
    static_assert(std::is_same_v<decltype(v3), std::vector<std::vector<int>>>);
    std::printf("v1=%zu v2=%zu v3=%zu v2.size=%zu\n", v1.size(), v2.size(), v3.size(), v2.size());
    return 0;
}
