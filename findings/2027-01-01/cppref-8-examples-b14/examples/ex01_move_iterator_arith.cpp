#include <iostream>
#include <iterator>
#include <vector>
#include <string>

int main()
{
    std::vector<std::string> v{"aa", "bb", "cc"};

    // operator+, operator-, operator+= move the underlying iterator
    auto it = std::make_move_iterator(v.begin());
    it += 2;                              // (7)
    std::cout << "after += 2: *it = '" << *it << "'\n";
    it -= 1;                              // (8)
    std::cout << "after -= 1: *it = '" << *it << "'\n";

    auto jt = it + 1;                     // (5)
    std::cout << "it + 1 -> '" << *jt << "'\n";
    auto kt = it - 1;                     // (6)
    std::cout << "it - 1 -> '" << *kt << "'\n";
    std::cout << "(it + 2) - (it) = " << ((it + 2) - it) << '\n';
}
