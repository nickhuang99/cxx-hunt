// std::logical_not<void> (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/logical_not_void.html
#include <functional>
#include <cstdio>
int main(){ std::logical_not<> f; printf("%d %d\n", (int)f(0), (int)f(7)); return 0; }
