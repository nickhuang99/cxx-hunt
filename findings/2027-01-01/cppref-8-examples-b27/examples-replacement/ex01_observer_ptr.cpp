#include <experimental/memory>
#include <functional>
#include <iostream>

int main()
{
    int x = 5;
    std::experimental::observer_ptr<int> p(&x);      // a non-owning observer

    std::cout << "*p = " << *p << '\n'
              << "p.get() == &x: " << (p.get() == &x) << '\n'
              << "operator bool: " << static_cast<bool>(p) << '\n';

    auto q = std::experimental::make_observer(&x);   // deduce the pointer type
    std::cout << "make_observer: " << *q << '\n'
              << "hash(p) == hash of same pointer: "
              << (std::hash<std::experimental::observer_ptr<int>>{}(p) ==
                  std::hash<std::experimental::observer_ptr<int>>{}(q)) << '\n';

    p.release();                                     // stop observing
    std::cout << std::boolalpha << "after release, empty: " << !p << '\n';
}
