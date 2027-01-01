#include <iostream>
#include <memory>

int main()
{
    std::allocator<int> a;
    using traits = std::allocator_traits<std::allocator<int>>;

    int* p = traits::allocate(a, 5);
    p[0] = 42;
    std::cout << "p[0] = " << p[0] << '\n';

    traits::deallocate(a, p, 5);   // calls a.deallocate(p, 5)
    std::cout << "deallocate() done\n";
}
