// std::lock_guard (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/lock_guard.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; int x=0; { std::lock_guard<std::mutex> g(m); x = 3; }
  { std::lock_guard<std::mutex> g(m, std::adopt_lock); }
  return 0; }
