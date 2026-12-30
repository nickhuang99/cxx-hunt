// C++ named requirement: TrivialType (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/TrivialType.html
#include <type_traits>
#include <cstdio>
struct T { int x; };
struct U { U(){} int x; };
int main(){ printf("%d %d\n", (int)std::is_trivial<T>::value, (int)std::is_trivial<U>::value); return 0; }
