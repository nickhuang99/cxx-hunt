// std::scoped_lock (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/scoped_lock.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m1, m2; int x=0; { std::scoped_lock lk(m1, m2); x = 7; } printf("%d\n", x); return 0; }
