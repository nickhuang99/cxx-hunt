#include <iostream>
#include <mdspan>
#include <vector>

int main()
{
    std::vector<int> v(12);
    std::mdspan<int, std::dextents<std::size_t, 2>> a(v.data(), 3, 4);
    std::cout << "size = " << a.size() << " (3*4)\n";
}
