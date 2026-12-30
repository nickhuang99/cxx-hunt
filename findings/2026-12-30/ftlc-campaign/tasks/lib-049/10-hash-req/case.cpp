// C++ named requirement: Hash (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/Hash.html
#include <functional>
#include <cstdio>
int main(){ std::hash<int> h; printf("%d\n", (int)(h(42) == std::hash<int>()(42))); return 0; }
