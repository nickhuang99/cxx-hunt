#include <iostream>
#include <memory>
#include <string>

int main()
{
    std::allocator<std::string> alloc;
    std::string* p = alloc.allocate(2);          // uninitialized storage for 2 strings

    std::allocator_traits<std::allocator<std::string>>::construct(alloc, p, "hello");
    std::allocator_traits<std::allocator<std::string>>::construct(alloc, p + 1, "world");

    std::cout << p[0] << ' ' << p[1] << '\n';

    std::allocator_traits<std::allocator<std::string>>::destroy(alloc, p + 1);
    std::allocator_traits<std::allocator<std::string>>::destroy(alloc, p);
    alloc.deallocate(p, 2);
    std::cout << "deallocated\n";
}
