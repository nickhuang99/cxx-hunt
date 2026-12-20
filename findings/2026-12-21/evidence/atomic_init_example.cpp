// cppreference / w/cpp/atomic/atomic_init — Example (draft)
// Requirement: C++11 <atomic>
// Design purpose: initialize an atomic object that was default-constructed (pre-C++20 atomics are
// not guaranteed to be initialized by the default constructor).
#include <atomic>
#include <iostream>

int main()
{
    std::atomic<int> a;
    std::atomic_init(&a, 42);
    std::cout << "a = " << a.load() << '\n';
    a.store(7);
    std::cout << "a = " << a.load() << '\n';
}
