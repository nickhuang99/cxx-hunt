// C++ named requirement: RandomNumberEngineAdaptor (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/RandomNumberEngineAdaptor.html
#include <random>
#include <cstdio>
int main(){ std::discard_block_engine<std::mt19937, 3, 2> a; a.seed(1); unsigned x = a();
  a.seed(1); unsigned y = a(); printf("%d\n", (int)(x == y)); return 0; }
