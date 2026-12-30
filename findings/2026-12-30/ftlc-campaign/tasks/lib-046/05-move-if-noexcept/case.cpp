// std::move_if_noexcept (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/move_if_noexcept.html
#include <utility>
#include <type_traits>
#include <cstdio>
struct A { A()=default; A(const A&)=default; A(A&&) noexcept = default; };
struct B { B()=default; B(const B&)=default; B(B&&) noexcept(false) {} };
int main(){ A a; B b;
  printf("%d %d\n", (int)std::is_same<decltype(std::move_if_noexcept(a)), A&&>::value,
    (int)std::is_same<decltype(std::move_if_noexcept(b)), B&&>::value); return 0; }
