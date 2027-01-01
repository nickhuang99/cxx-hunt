#include <future>
#include <iostream>

int main()
{
    std::promise<int> p1, p2;
    auto f1 = p1.get_future();
    auto f2 = p2.get_future();

    p1.swap(p2);                           // exchange the shared states of the two promises

    p2.set_value(1);
    std::cout << "p2 (after swap) value = " << f1.get() << '\n';
    p1.set_value(2);
    std::cout << "p1 (after swap) value = " << f2.get() << '\n';
}
