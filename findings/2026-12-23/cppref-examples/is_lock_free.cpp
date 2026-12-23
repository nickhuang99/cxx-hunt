#include <atomic>
#include <iostream>

int main()
{
    int value = 0;
    std::atomic_ref<int> ref(value);
    std::cout << std::boolalpha
              << "is_lock_free: " << ref.is_lock_free() << '\n'
              << "is_always_lock_free: " << std::atomic_ref<int>::is_always_lock_free << '\n';
}
