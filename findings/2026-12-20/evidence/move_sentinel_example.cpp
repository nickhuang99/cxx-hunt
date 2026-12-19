// cppreference / w/cpp/iterator/move_sentinel — Example (draft)
// Requirement: C++20 <iterator>
// Design purpose: adapt an existing sentinel so it can be paired with std::move_iterator in a range.
#include <array>
#include <iostream>
#include <iterator>
#include <string>

int main()
{
    std::array<std::string, 3> a{{"alpha", "beta", "gamma"}};
    std::move_iterator<std::array<std::string, 3>::iterator> first(a.begin());
    std::move_sentinel<std::array<std::string, 3>::iterator> last(a.end());
    for (; first != last; ++first) {
        std::string s = *first;
        std::cout << s << ' ';
    }
    std::cout << '\n';
    std::cout << "moved-from first element empty: " << a[0].empty() << '\n';
}
