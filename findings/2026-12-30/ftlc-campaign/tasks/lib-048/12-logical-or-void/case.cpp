// std::logical_or<void> (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/logical_or_void.html
#include <functional>
#include <cstdio>
int main(){ std::logical_or<> f; printf("%d %d\n", (int)f(0, 5), (int)f(1, 0)); return 0; }
