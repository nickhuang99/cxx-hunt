#include <iostream>
#include <memory>

int main()
{
    std::shared_ptr<int> p = std::make_shared<int>(42);
    std::shared_ptr<int> q = std::atomic_load(&p);      // atomic load (deprecated in C++20)
    std::atomic_store(&p, std::make_shared<int>(7));    // atomic store
    std::shared_ptr<int> r = std::atomic_load(&p);
    std::cout << *q << ' ' << *r << '\n';
}
