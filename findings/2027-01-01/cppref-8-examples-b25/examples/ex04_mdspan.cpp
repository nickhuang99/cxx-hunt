#include <iostream>
#include <mdspan>
#include <vector>

int main()
{
    std::vector<int> v{1, 2, 3, 4, 5, 6};
    std::mdspan<int, std::dextents<std::size_t, 2>> a(v.data(), 2, 3);

    std::cout << "rank=" << a.rank() << " extents(" << a.extent(0) << ',' << a.extent(1) << ")\n"
              << "a(1,2)=" << a(1, 2) << '\n'
              << "size=" << a.size() << '\n';
}
