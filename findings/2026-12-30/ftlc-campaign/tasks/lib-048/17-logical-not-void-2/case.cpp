// std::logical_not<void> (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/logical_not_void.html
#include <functional>
#include <cstdio>
int main(){ std::logical_not<void> f; int* p = nullptr; printf("%d %d\n", (int)f(p), (int)f(&p)); return 0; }
