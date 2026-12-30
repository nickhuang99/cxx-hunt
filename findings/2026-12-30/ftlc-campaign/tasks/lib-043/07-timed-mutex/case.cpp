// C++ named requirement: TimedMutex (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/TimedMutex.html
#include <mutex>
#include <chrono>
#include <cstdio>
int main(){ std::timed_mutex m; bool a = m.try_lock_for(std::chrono::milliseconds(10));
  if (a) m.unlock(); printf("%d\n", (int)a); return 0; }
