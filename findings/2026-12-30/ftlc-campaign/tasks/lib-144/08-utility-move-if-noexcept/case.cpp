#include <utility>
#include <type_traits>
#include <cstdio>
struct A { A() = default; A(const A&) {} };
int main() {
    int x = 1;
    auto&& r = std::move_if_noexcept(x);
    std::printf("copy=%d val=%d\n", (int)std::is_lvalue_reference<decltype(r)>::value, r);
    return 0;
}
