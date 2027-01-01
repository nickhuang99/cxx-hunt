#include <iostream>
#include <iterator>
#include <vector>
#include <string>

int main()
{
    std::vector<std::string> v{"x", "y", "z"};
    auto first = std::make_move_iterator(v.begin());
    std::move_sentinel<std::vector<std::string>::iterator> last(v.end());

    // (2) move_iterator - move_sentinel  ->  i.base() - s.base()
    std::cout << "last - first (as sentinel - iterator): " << (last - first) << '\n'
              << "first - last (as iterator - sentinel): " << (first - last) << '\n';
}
