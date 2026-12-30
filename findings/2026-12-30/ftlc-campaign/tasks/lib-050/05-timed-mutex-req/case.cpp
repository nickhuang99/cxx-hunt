// C++ named requirement: TimedMutex (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/TimedMutex.html
#include <mutex>
#include <chrono>
#include <cstdio>
int main(){ std::timed_mutex m; bool a = m.try_lock_until(std::chrono::steady_clock::now());
  if (a) m.unlock(); printf("%d\n", 1); return 0; }
