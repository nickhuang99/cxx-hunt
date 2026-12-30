// std::recursive_mutex (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/recursive_mutex.html
#include <mutex>
#include <cstdio>
std::recursive_mutex m;
int f(int n){ std::lock_guard<std::recursive_mutex> g(m); return n<=0 ? 0 : n + f(n-1); }
int main(){ printf("%d\n", f(4)); return 0; }
