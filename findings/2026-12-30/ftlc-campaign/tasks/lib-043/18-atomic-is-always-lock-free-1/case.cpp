// std::atomic::is_always_lock_free (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomics/atomic/is_always_lock_free.html
#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{1}; printf("%d %d\n", (int)a.is_lock_free(), (int)std::atomic<int>::is_always_lock_free); return 0; }
