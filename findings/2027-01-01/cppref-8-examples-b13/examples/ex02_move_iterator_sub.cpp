#include <iostream>
#include <iterator>
#include <vector>

int main()
{
    std::vector<int> v{10, 20, 30, 40, 50};
    auto first = std::make_move_iterator(v.begin());
    auto last  = std::make_move_iterator(v.end());

    // the distance between two move_iterators is the distance between their bases
    std::cout << "last - first = " << (last - first) << '\n'
              << "first - first = " << (first - first) << '\n';
}
