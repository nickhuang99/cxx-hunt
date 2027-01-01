#include <iostream>
#include <memory>
#include <tuple>

int main()
{
    std::allocator<int> alloc;
    int v = 5;
    auto args = std::uses_allocator_construction_args<int>(alloc, v);
    std::cout << "tuple size = " << std::tuple_size_v<decltype(args)> << '\n'
              << "first value = " << std::get<0>(args) << '\n';
}
