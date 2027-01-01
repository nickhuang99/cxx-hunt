#include <iostream>
#include <mdspan>

int main()
{
    std::extents<int, 2, 3> e;             // static extents: rank 2, dims 2 and 3
    std::cout << "rank=" << e.rank() << " extent(0)=" << e.extent(0)
              << " extent(1)=" << e.extent(1) << '\n';
    std::cout << std::boolalpha << "dynamic: " << std::extents<int, std::dynamic_extent, 3>{4}.extent(0)
              << '\n';
}
