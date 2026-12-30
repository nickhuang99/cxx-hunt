// std::swap(std::shared_lock) (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/shared_lock/swap2.html
#include <shared_mutex>
#include <cstdio>
int main(){ std::shared_timed_mutex m; std::shared_lock<std::shared_timed_mutex> a(m), b;
  swap(a, b); printf("%d %d\n", (int)a.owns_lock(), (int)b.owns_lock()); return 0; }
