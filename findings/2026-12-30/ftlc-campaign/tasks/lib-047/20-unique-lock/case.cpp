// std::unique_lock (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/unique_lock.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; std::unique_lock<std::mutex> lk(m, std::defer_lock);
  bool before = lk.owns_lock(); lk.lock(); bool mid = lk.owns_lock(); lk.unlock(); lk.lock();
  printf("%d %d %d\n", (int)before, (int)mid, (int)lk.owns_lock()); return 0; }
