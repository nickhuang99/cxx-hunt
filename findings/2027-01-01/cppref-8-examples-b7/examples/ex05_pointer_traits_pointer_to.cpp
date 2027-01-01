#include <iostream>
#include <memory>

struct fancy
{
    int* p;
    using element_type = int;
    static fancy pointer_to(int& r) noexcept { return fancy{std::addressof(r)}; }
};

int main()
{
    int x = 42;
    int* p = std::pointer_traits<int*>::pointer_to(x);   // (2) T* specialization
    fancy f = std::pointer_traits<fancy>::pointer_to(x);  // (1) calls fancy::pointer_to
    std::cout << "*p = " << *p << '\n'
              << "*f.p = " << *f.p << '\n'
              << "p == &x: " << std::boolalpha << (p == &x) << '\n';
}
