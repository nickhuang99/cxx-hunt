#include <future>
#include <iostream>
#include <utility>

int main()
{
    std::future<int> f1;                       // (1) no shared state -> valid() == false
    std::cout << std::boolalpha
              << "f1.valid() = " << f1.valid() << '\n';

    std::promise<int> p;
    std::future<int> f2 = p.get_future();      // has a shared state
    std::future<int> f3 = std::move(f2);       // (2) move: f2 becomes invalid

    std::cout << "f2.valid() after move = " << f2.valid() << '\n'
              << "f3.valid() = " << f3.valid() << '\n';
    p.set_value(7);
    std::cout << "f3.get() = " << f3.get() << '\n';
}
