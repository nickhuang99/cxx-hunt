// C++ named requirement: StandardLayoutType (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/StandardLayoutType.html
#include <type_traits>
#include <cstddef>
#include <cstdio>
struct S { int a; char b; };
int main(){ printf("%d %zu\n", (int)std::is_standard_layout<S>::value, offsetof(S, b)); return 0; }
