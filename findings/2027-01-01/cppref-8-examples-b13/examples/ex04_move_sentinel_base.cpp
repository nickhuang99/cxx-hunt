#include <iostream>
#include <iterator>
#include <vector>

int main()
{
    std::vector<int> v{1, 2, 3};
    auto end_iter = v.end();
    std::move_sentinel<std::vector<int>::iterator> s(end_iter);

    // base() returns the underlying sentinel
    std::cout << std::boolalpha << "s.base() == v.end(): " << (s.base() == end_iter) << '\n';
}
