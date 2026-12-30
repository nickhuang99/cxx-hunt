// C++ named requirement: BasicLockable (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/BasicLockable.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; m.lock(); m.unlock(); printf("%d\n", 1); return 0; }
