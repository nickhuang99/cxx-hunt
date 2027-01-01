#include <algorithm>
#include <functional>
#include <iostream>
#include <vector>

int main()
{
    std::ranges::less lt;                    // transparent comparison object

    std::cout << std::boolalpha << lt(1, 2) << '\n'     // true
              << lt(2, 1) << '\n'                      // false
              << lt(2, 2) << '\n';                      // false

    std::vector<int> v{3, 1, 2};
    std::ranges::sort(v, lt);
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
}
