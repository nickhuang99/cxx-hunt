// std::async (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/async.html
#include <future>
#include <cstdio>
int f(int x){ return x * 2; }
int main(){ auto fut = std::async(std::launch::deferred, f, 21); printf("%d\n", fut.get()); return 0; }
