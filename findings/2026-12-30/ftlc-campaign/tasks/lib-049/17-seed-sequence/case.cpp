// C++ named requirement: SeedSequence (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/SeedSequence.html
#include <random>
#include <cstdio>
int main(){ std::seed_seq s{1, 2, 3, 4}; std::mt19937 g(s); printf("%d\n", (int)(g() == g())); return 0; }
