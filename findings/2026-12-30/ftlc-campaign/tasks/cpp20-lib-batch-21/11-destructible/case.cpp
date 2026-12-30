// 11-destructible — std::destructible<T> (ISO [concept.destructible])
// 引入动机：要求 T 可析构（nothrow 析构，或 T& 的析构）。
// 穿透用例：约束模板 + 删除析构/私有析构/抛出析构/数组/void/引用/cv 边界。
#include <concepts>
#include <iostream>
#include <type_traits>

struct NoDtor { ~NoDtor() = delete; };
struct PrivDtor { private: ~PrivDtor() = default; };
struct ThrowDtor { ~ThrowDtor() noexcept(false) {} };
struct VOk { ~VOk() noexcept = default; };
struct Abs { virtual void f() = 0; };

template <std::destructible T> int kill(T&&) { return 1; }

int main() {
  std::cout << "use=" << kill(1) << ',' << kill(VOk{}) << ',' << kill(0)
            << "|d=" << std::destructible<int> << std::destructible<const int> << std::destructible<int&>
            << std::destructible<int&&> << std::destructible<int[3]> << std::destructible<int[]>
            << std::destructible<void> << std::destructible<const void> << std::destructible<void*>
            << std::destructible<VOk> << std::destructible<Abs>
            << std::destructible<NoDtor> << std::destructible<PrivDtor> << std::destructible<ThrowDtor>
            << std::destructible<int(*)(int)> << std::destructible<int(int)>
            << "|reference=" << std::destructible<NoDtor&> << std::destructible<ThrowDtor&>
            << "|np=" << std::is_nothrow_destructible_v<int> << std::is_nothrow_destructible_v<ThrowDtor>
            << '\n';
  return 0;
}
