#include <iostream>
#include <mutex>
#include <shared_mutex>

int main()
{
    std::shared_mutex m1, m2;
    std::shared_lock<std::shared_mutex> a(m1), b(m2);

    a.swap(b);                             // exchange the internal states of the locks

    std::cout << std::boolalpha
              << "a.mutex() == &m2: " << (a.mutex() == &m2) << '\n'
              << "b.mutex() == &m1: " << (b.mutex() == &m1) << '\n';
}
