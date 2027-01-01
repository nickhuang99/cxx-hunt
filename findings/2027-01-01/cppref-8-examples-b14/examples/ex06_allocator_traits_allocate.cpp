#include <iostream>
#include <memory>
#include <string>

int main()
{
    std::allocator<std::string> a;

    // allocate storage for n objects, without constructing them
    std::string* p = std::allocator_traits<std::allocator<std::string>>::allocate(a, 3);
    std::cout << std::boolalpha << "allocate(3) returned non-null: " << (p != nullptr) << '\n';

    // (2) with a hint (ignored by the standard allocator)
    std::string* q = std::allocator_traits<std::allocator<std::string>>::allocate(a, 2, p);
    std::cout << "allocate(2, hint) returned non-null: " << (q != nullptr) << '\n';

    std::allocator_traits<std::allocator<std::string>>::deallocate(a, q, 2);
    std::allocator_traits<std::allocator<std::string>>::deallocate(a, p, 3);
}
