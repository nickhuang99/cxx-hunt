#include <atomic>
#include <iostream>

int main()
{
    std::atomic<int> a{42};          // (2) value ctor
    std::cout << "a = " << a.load() << '\n';

    std::atomic<int> b(a.load());    // (2) again
    std::atomic<int> c = b.load();   // (2)
    std::cout << "b = " << b.load() << ", c = " << c.load() << '\n';

    // std::atomic is not copyable:  std::atomic<int> d = a;  // error
    static_assert(!std::is_copy_constructible_v<std::atomic<int>>);
    std::cout << "std::atomic<int> is copy-constructible: "
              << std::is_copy_constructible_v<std::atomic<int>> << '\n';
}
