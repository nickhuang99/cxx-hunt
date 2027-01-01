#include <iostream>
#include <ranges>
#include <vector>

int main()
{
    std::vector<int> v{1, 2, 3};
    std::ranges::subrange sr(v.begin(), v.end());  // a view_interface-derived view

    std::cout << "sr.front() = " << sr.front() << '\n';  // inherited view_interface::front
}
