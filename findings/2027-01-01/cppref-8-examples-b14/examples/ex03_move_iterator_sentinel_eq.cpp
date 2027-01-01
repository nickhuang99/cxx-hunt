#include <iostream>
#include <iterator>
#include <vector>
#include <string>

int main()
{
    std::vector<std::string> v{"a", "b"};
    std::move_sentinel<std::vector<std::string>::iterator> end(v.end());
    auto it = std::make_move_iterator(v.begin());

    std::cout << std::boolalpha
              << "it == end:   " << (it == end) << '\n'
              << "end == it:   " << (end == it) << '\n';

    ++it; ++it;                           // advance to the end
    std::cout << "after ++ twice, it == end: " << (it == end) << '\n';
}
