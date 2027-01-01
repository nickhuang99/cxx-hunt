#include <iostream>
#include <memory>
#include <sstream>
#include <syncstream>

int main()
{
    std::stringbuf target;
    std::allocator<char> alloc;
    std::basic_syncbuf<char> out(&target, alloc);

    // returns a copy of the allocator given to the constructor
    auto got = out.get_allocator();
    std::cout << std::boolalpha << "get_allocator() == alloc: " << (got == alloc) << '\n';
}
