#include <iostream>
#include <iterator>
#include <vector>

int main()
{
    std::vector<int> v{1, 2, 3};
    std::move_iterator<std::vector<int>::iterator> first(v.begin());
    std::move_sentinel<std::vector<int>::iterator> last(v.end());
    for (; first != last; ++first)
        std::cout << *first << ' ';
    std::cout << '\n';
}
