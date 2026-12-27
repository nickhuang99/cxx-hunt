#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main()
{
    std::vector<int> v{1, 2, 3, 4, 5};
    // ranges::iter_swap swaps the values two iterators point to
    std::ranges::iter_swap(v.begin(), v.begin() + 4);
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';   // 5 2 3 4 1
}
