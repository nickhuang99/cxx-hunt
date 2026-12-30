// 13-default_initializable — std::default_initializable<T> (ISO [concept.default.init])
// 引入动机：要求 T 可默认初始化（T() 与 T{} 语义差别的 concept 包装）。
// 穿透用例：约束模板 + 无默认构造/显式默认构造/数组/引用/void/聚合/私有边界。
#include <concepts>
#include <iostream>
#include <type_traits>

struct NoDef { NoDef(int) {} };
struct ExpDef { int x = 5; explicit ExpDef() = default; };
struct DeletedDef { DeletedDef() = delete; };
struct Agg { int x; long y; };
struct PrivDef { private: PrivDef() = default; };

template <std::default_initializable T> T make() { return T(); }

int main() {
  std::cout << "use=" << make<int>() << ',' << make<long>() << ',' << make<ExpDef>().x
            << ',' << make<Agg>().y
            << "|di=" << std::default_initializable<int> << std::default_initializable<long>
            << std::default_initializable<Agg> << std::default_initializable<ExpDef>
            << std::default_initializable<int[3]> << std::default_initializable<int[]>
            << std::default_initializable<int&> << std::default_initializable<int&&>
            << std::default_initializable<void> << std::default_initializable<const void>
            << std::default_initializable<NoDef> << std::default_initializable<DeletedDef>
            << std::default_initializable<PrivDef> << std::default_initializable<void*>
            << "|eq=" << (std::default_initializable<int> == std::is_default_constructible_v<int>)
            << '\n';
  return 0;
}
