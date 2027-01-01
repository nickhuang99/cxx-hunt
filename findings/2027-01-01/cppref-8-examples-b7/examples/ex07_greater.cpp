#include <functional>
#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
    std::greater<> gt;                     // transparent (C++14)
    std::cout << std::boolalpha
              << "gt(3, 2) = " << gt(3, 2) << '\n'
              << "gt(2, 3) = " << gt(2, 3) << '\n'
              << "gt(2, 2) = " << gt(2, 2) << '\n';

    std::vector<int> v{3, 1, 2};
    std::sort(v.begin(), v.end(), std::greater<>{});
    std::cout << "sorted descending:";
    for (int x : v) std::cout << ' ' << x;
    std::cout << '\n';
}
