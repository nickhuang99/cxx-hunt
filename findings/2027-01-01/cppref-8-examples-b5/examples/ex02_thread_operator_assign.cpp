#include <iostream>
#include <thread>
#include <utility>

void hello()
{
    std::cout << "worker thread\n";
}

int main()
{
    std::thread a(hello);
    std::thread b;                 // not joinable
    std::cout << std::boolalpha
              << "b.joinable() before = " << b.joinable() << '\n';

    b = std::move(a);              // move assignment: a becomes empty
    std::cout << "a.joinable() after move-assign = " << a.joinable() << '\n'
              << "b.joinable() after move-assign = " << b.joinable() << '\n';
    b.join();
    std::cout << "joined\n";
}
