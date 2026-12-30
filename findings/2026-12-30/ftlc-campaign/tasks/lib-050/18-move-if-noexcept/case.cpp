// std::move_if_noexcept (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/move_if_noexcept.html
#include <utility>
#include <type_traits>
#include <cstdio>
struct A { A() = default; A(A&&) noexcept = default; };
int main(){ A a; printf("%d\n", (int)std::is_same<decltype(std::move_if_noexcept(a)), A&&>::value); return 0; }
