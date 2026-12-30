#include <iostream>
#include <iterator>
#include <vector>

int main()
{
    std::vector<int> v{1, 2, 3};
    std::move_iterator<std::vector<int>::iterator> mi(v.begin());
    mi = std::move_iterator<std::vector<int>::iterator>(v.begin() + 2);
    std::cout << *mi << '\n';
    std::move_iterator<std::vector<int>::const_iterator> ci(v.cbegin());
    ci = mi;                       // converting assignment (C++20)
    std::cout << *ci << '\n';
}
