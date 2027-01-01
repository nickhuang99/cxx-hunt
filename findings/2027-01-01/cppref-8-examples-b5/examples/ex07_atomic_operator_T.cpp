#include <atomic>
#include <iostream>

int main()
{
    std::atomic<int> a{7};
    int v = a;                       // operator T(): equivalent to a.load()
    std::cout << "a = " << a << " (operator T) == a.load() " << (v == a.load()) << '\n';

    a = 11;                          // equivalent to a.store(11)
    std::cout << "after a = 11: " << a << '\n';
}
