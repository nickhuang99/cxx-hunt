#include <iostream>
#include <iterator>
#include <vector>

int main()
{
    std::vector<int> v{1, 2, 3};
    std::move_sentinel<std::vector<int>::iterator> a(v.begin());
    std::move_sentinel<std::vector<int>::iterator> b(v.end());

    a = b;                                  // assigns the underlying sentinel
    std::cout << std::boolalpha << "a.base() == b.base(): " << (a.base() == b.base()) << '\n'
              << "a == end(): " << (a == std::move_iterator(v.end())) << '\n';
}
