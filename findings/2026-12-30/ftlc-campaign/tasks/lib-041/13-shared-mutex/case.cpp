// std::shared_mutex (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/shared_mutex.html
#include <shared_mutex>
#include <mutex>
#include <cstdio>
int main(){ std::shared_mutex m; int x=0;
  { std::shared_lock<std::shared_mutex> lk(m); x = 1; }
  { std::unique_lock<std::shared_mutex> lk(m); x = 2; }
  printf("%d\n", x); return 0; }
