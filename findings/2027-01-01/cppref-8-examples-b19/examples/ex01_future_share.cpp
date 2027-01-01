#include <future>
#include <iostream>

int main()
{
    std::promise<int> p;
    std::future<int> f = p.get_future();
    std::shared_future<int> sf = f.share();       // transfer the shared state to a shared_future

    p.set_value(42);
    // several shared_future copies may reference the same shared state
    auto c1 = sf, c2 = sf;
    std::cout << "c1.get() = " << c1.get() << ", c2.get() = " << c2.get() << '\n'
              << std::boolalpha << "f.valid() after share(): " << f.valid() << '\n';
}
