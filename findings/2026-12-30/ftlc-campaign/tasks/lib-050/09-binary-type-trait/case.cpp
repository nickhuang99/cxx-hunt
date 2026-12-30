// C++ named requirement: BinaryTypeTrait (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/BinaryTypeTrait.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::is_same<int,int>::value, (int)std::is_same<int,char>::value); return 0; }
