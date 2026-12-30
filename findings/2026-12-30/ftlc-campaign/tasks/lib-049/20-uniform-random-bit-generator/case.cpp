// C++ named requirement: UniformRandomBitGenerator (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/UniformRandomBitGenerator.html
#include <random>
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::mt19937::min(), (int)std::mt19937::max() == 4294967295U ? 1 : (int)std::mt19937::max()); return 0; }
