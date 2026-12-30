// C++ named requirement: Lockable (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/Lockable.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; bool a = m.try_lock(); if (a) m.unlock(); printf("%d\n", (int)a); return 0; }
