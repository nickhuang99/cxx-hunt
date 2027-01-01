#include <iostream>
#include <ranges>
#include <vector>

int main()
{
    std::vector<int> v{1, 2, 3, 4};
    std::ranges::subrange sr(v.begin(), v.end());  // a view_interface-derived view

    std::cout << "sr.size() = " << sr.size() << '\n';  // inherited view_interface::size
}
