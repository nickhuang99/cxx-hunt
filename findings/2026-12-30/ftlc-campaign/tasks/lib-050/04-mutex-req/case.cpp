// C++ named requirement: Mutex (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/Mutex.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; m.lock(); bool again = m.try_lock(); m.unlock(); printf("%d\n", (int)!again); return 0; }
