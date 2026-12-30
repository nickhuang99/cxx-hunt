// std::recursive_timed_mutex (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/recursive_timed_mutex.html
#include <mutex>
#include <chrono>
#include <cstdio>
int main(){ std::recursive_timed_mutex m; bool a = m.try_lock_for(std::chrono::milliseconds(5));
  bool b = m.try_lock_for(std::chrono::milliseconds(5)); if (b) m.unlock(); if (a) m.unlock();
  printf("%d %d\n", (int)a, (int)b); return 0; }
