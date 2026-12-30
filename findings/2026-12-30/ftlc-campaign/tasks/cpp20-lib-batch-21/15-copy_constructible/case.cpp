// 15-copy_constructible — std::copy_constructible<T> (ISO [concept.copyconstructible])
// 引入动机：move_constructible<T> 且可从 const T& 与 T& 构造 movable。
// 穿透用例：约束模板 + 仅移动/隐式拷贝/引用/数组/void 边界。
#include <concepts>
#include <iostream>
#include <type_traits>

struct MoveOnly { MoveOnly() = default; MoveOnly(MoveOnly&&) = default; MoveOnly(const MoveOnly&) = delete; };
struct CopyOnlyImplicit { CopyOnlyImplicit() = default; CopyOnlyImplicit(const CopyOnlyImplicit&) = default; };
struct CopyExplicit { CopyExplicit() = default; explicit CopyExplicit(const CopyExplicit&) = default; };
struct CopyNoDef { CopyNoDef(const CopyNoDef&) = default; };
struct Both { int v = 7; };
struct ExpCopy { int v = 5; ExpCopy() = default; explicit ExpCopy(const ExpCopy&) = default; ExpCopy(ExpCopy&&) = default; ExpCopy& operator=(const ExpCopy&) = default; ExpCopy& operator=(ExpCopy&&) = default; };

template <std::copy_constructible T> T dup(const T& x) { return T(x); }

int main() {
  Both b;
  std::cout << "use=" << dup(b).v << ',' << dup(5) << "|cc=" << std::copy_constructible<int>
            << std::copy_constructible<const int> << std::copy_constructible<Both>
            << std::copy_constructible<CopyOnlyImplicit> << std::copy_constructible<MoveOnly>
            << std::copy_constructible<CopyExplicit> << std::copy_constructible<CopyNoDef>
            << std::copy_constructible<int&> << std::copy_constructible<const int&>
            << std::copy_constructible<void> << std::copy_constructible<int[3]>
            << "|ex=" << std::copy_constructible<ExpCopy> << std::is_convertible_v<ExpCopy&, ExpCopy> << std::convertible_to<ExpCopy&, ExpCopy> << std::copyable<ExpCopy>
            << "|st=" << (std::copy_constructible<Both> == (std::move_constructible<Both> && std::is_constructible_v<Both, Both&> && std::is_constructible_v<Both, const Both&> && std::is_convertible_v<Both&, Both> && std::is_convertible_v<const Both&, Both>))
            << '\n';
  return 0;
}
