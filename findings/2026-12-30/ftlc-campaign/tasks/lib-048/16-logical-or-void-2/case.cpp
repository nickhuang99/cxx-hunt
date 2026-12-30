// std::logical_or<void> (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/logical_or_void.html
#include <functional>
#include <cstdio>
int main(){ std::logical_or<void> f; int* p = nullptr; printf("%d %d\n", (int)f(p, p), (int)f(0, 1)); return 0; }
