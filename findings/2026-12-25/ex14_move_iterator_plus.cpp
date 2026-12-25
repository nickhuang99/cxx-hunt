#include <iostream>
#include <iterator>
#include <vector>

int main()
{
    std::vector<int> v{10, 20, 30, 40, 50};
    std::move_iterator it{v.begin()};

    auto it3 = 3 + it;
    std::cout << *it3 << '\n';

    auto back = it + 2;
    std::cout << *back << '\n';
}
