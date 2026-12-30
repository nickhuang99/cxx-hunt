// C++ named requirement: TransformationTrait (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/TransformationTrait.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d\n", (int)std::is_same<std::remove_const<const int>::type, int>::value); return 0; }
