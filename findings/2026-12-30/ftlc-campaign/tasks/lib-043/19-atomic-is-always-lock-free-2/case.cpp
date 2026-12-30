// std::atomic::is_always_lock_free (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/atomics/atomic/is_always_lock_free.html
#include <atomic>
#include <cstdio>
struct P { int x; int y; };
int main(){ printf("%d %d\n", (int)std::atomic<P>::is_always_lock_free, (int)sizeof(std::atomic<P>) >= sizeof(P)); return 0; }
