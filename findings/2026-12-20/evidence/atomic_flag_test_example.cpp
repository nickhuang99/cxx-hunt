// cppreference / w/cpp/atomic/atomic_flag_test — Example (draft)
// Requirement: C++20 <atomic>
// Design purpose: atomic_flag is always lock-free; atomic_flag_test reads its state without
// changing it (contrast with test_and_set which sets it).
#include <atomic>
#include <iostream>

int main()
{
    std::atomic_flag f = ATOMIC_FLAG_INIT;
    std::cout << "initial: " << std::atomic_flag_test(&f) << '\n';
    bool was_set = f.test_and_set();
    std::cout << "test_and_set returned: " << was_set << '\n';
    std::cout << "after set: " << std::atomic_flag_test(&f) << '\n';
}
