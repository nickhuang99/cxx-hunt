// std::bit_or (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/bit_or.html
#include <functional>
#include <cstdio>
int main(){ std::bit_or<int> f; printf("%d %d\n", f(3, 5), (int)std::bit_or<void>()(6, 3)); return 0; }
