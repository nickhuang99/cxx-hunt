// 14-move_constructible — std::move_constructible<T> (ISO [concept.moveconstructible])
// 引入动机：T 可从 T&& 构造且可析构，作为 movable/copyable 的基。
// 穿透用例：约束模板 + 仅拷贝/被删/引用/const/数组/void 边界。
#include <concepts>
#include <iostream>
#include <type_traits>

struct CopyOnly { int v = 1; CopyOnly() = default; CopyOnly(const CopyOnly&) = default; CopyOnly(CopyOnly&&) = delete; };
struct MoveOnly { int v = 2; MoveOnly() = default; MoveOnly(MoveOnly&&) = default; MoveOnly(const MoveOnly&) = delete; };
struct Both { int v = 3; Both() = default; Both(const Both&) = default; Both(Both&&) = default; };
struct NoDtor { NoDtor() = default; ~NoDtor() = delete; };

template <std::move_constructible T> T pass(T&& x) { return T(static_cast<T&&>(x)); }

int main() {
  Both b; MoveOnly m;
  std::cout << "use=" << pass(Both(b)).v << ',' << pass(std::move(m)).v
            << "|mc=" << std::move_constructible<int> << std::move_constructible<Both>
            << std::move_constructible<MoveOnly> << std::move_constructible<CopyOnly>
            << std::move_constructible<int&> << std::move_constructible<const int&>
            << std::move_constructible<int&&> << std::move_constructible<void>
            << std::move_constructible<int[3]> << std::move_constructible<NoDtor>
            << std::move_constructible<void*>
            << "|st=" << (std::move_constructible<Both> == std::is_move_constructible_v<Both>)
            << (std::move_constructible<CopyOnly> == (std::is_move_constructible_v<CopyOnly> && std::is_constructible_v<CopyOnly, CopyOnly&&>))
            << '\n';
  return 0;
}
