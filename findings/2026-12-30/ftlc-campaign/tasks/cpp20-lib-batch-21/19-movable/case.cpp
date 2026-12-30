// 19-movable — std::movable<T> (ISO [concept.movable])
// 引入动机：move_constructible<T> && assignable_from<T&, T> && swappable<T>。
// 穿透用例：约束模板 + 仅移动/仅拷贝/引用/数组/void 边界。
#include <concepts>
#include <iostream>
#include <type_traits>
#include <utility>

struct Mov { int v = 1; Mov() = default; Mov(Mov&&) = default; Mov& operator=(Mov&&) = default; Mov(const Mov&) = delete; };
struct CopyOnly { CopyOnly() = default; CopyOnly(const CopyOnly&) = default; CopyOnly(CopyOnly&&) = delete; CopyOnly& operator=(const CopyOnly&) = default; };
struct MoveNoAsg { MoveNoAsg() = default; MoveNoAsg(MoveNoAsg&&) = default; MoveNoAsg& operator=(MoveNoAsg&&) = delete; };
struct Full { int v = 2; };

template <std::movable T> T run(T a) { T b{}; T c = static_cast<T&&>(a); b = static_cast<T&&>(c); using std::swap; swap(a, b); return b; }

int main() {
  Mov m;
  Full f = run(Full{}); Mov mm = run(Mov{});
  std::cout << "use=" << f.v << ',' << mm.v
            << "|mv=" << std::movable<int> << std::movable<double> << std::movable<Full>
            << std::movable<Mov> << std::movable<CopyOnly> << std::movable<MoveNoAsg>
            << std::movable<int&> << std::movable<const int> << std::movable<void>
            << std::movable<int[3]> << std::movable<int*>
            << "|st=" << (std::movable<Full> == (std::move_constructible<Full> && std::assignable_from<Full&, Full> && std::swappable<Full>))
            << (std::movable<Mov> == 1)
            << (std::movable<CopyOnly> == 0)
            << '\n';
  (void)m;
  return 0;
}
