#include <iostream>
#include <memory>

struct S
{
    int v;
    S(int x) : v(x) {}
    ~S() { std::cout << "~S(" << v << ")\n"; }
};

int main()
{
    std::allocator<S> a;
    using traits = std::allocator_traits<std::allocator<S>>;

    S* p = traits::allocate(a, 1);
    traits::construct(a, p, 7);                 // build the object in place
    std::cout << "p->v = " << p->v << '\n';

    traits::destroy(a, p);                      // calls the destructor (prints ~S(7))
    traits::deallocate(a, p, 1);
    std::cout << "destroyed and deallocated\n";
}
