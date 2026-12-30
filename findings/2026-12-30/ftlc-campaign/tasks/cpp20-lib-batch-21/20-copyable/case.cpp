// 20-copyable — std::copyable<T> (ISO [concept.copyable])
// 引入动机：copy_constructible<T> && movable<T> && assignable_from<T&, T> && assignable_from<T&, const T&>。
// 穿透用例：约束模板 + 仅移动/显式拷贝/赋值删除引用/数组/void 边界。
#include <concepts>
#include <iostream>
#include <type_traits>

struct Plain { int v = 3; };
struct MoveOnly { MoveOnly() = default; MoveOnly(MoveOnly&&) = default; MoveOnly(const MoveOnly&) = delete; MoveOnly& operator=(MoveOnly&&) = default; };
struct CopyNoAsg { CopyNoAsg() = default; CopyNoAsg(const CopyNoAsg&) = default; CopyNoAsg& operator=(const CopyNoAsg&) = delete; };
struct CopyAssignFromConst { int v = 0; CopyAssignFromConst() = default; CopyAssignFromConst(const CopyAssignFromConst&) = default; CopyAssignFromConst& operator=(CopyAssignFromConst&) { return *this; } };
struct Copy { int v = 4; };

template <std::copyable T> T cp(T x) { T y = x; y = x; return y; }

int main() {
  std::cout << "use=" << cp(Plain{}).v << ',' << cp(Copy{}).v << ',' << cp(7)
            << "|cb=" << std::copyable<int> << std::copyable<double> << std::copyable<Plain>
            << std::copyable<MoveOnly> << std::copyable<CopyNoAsg> << std::copyable<CopyAssignFromConst>
            << std::copyable<int&> << std::copyable<const int> << std::copyable<void>
            << std::copyable<int[3]> << std::copyable<int*>
            << "|st=" << (std::copyable<Plain> == (std::copy_constructible<Plain> && std::movable<Plain> && std::assignable_from<Plain&, Plain> && std::assignable_from<Plain&, const Plain&>))
            << (std::copyable<MoveOnly> == 0)
            << '\n';
  return 0;
}
