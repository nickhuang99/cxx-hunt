// 17-equality_comparable — std::equality_comparable<T> / equality_comparable_with<T,U> (ISO [concept.equalitycomparable])
// 引入动机：要求 == 可用且结果可转为 bool，并保持对称性（布尔测试语义）。
// 穿透用例：约束模板 + 自定义 operator==/!=/非对称/返回非 bool 边界。
#include <concepts>
#include <iostream>
#include <type_traits>
#include <string>

struct Eq { int v; friend bool operator==(Eq a, Eq b) { return a.v == b.v; } };
struct OnlyEq { int v; friend bool operator==(OnlyEq a, OnlyEq b) { return a.v == b.v; } };
struct NonBoolRes { friend int operator==(NonBoolRes, NonBoolRes) { return 1; } };
struct NoEq { int v; };
struct ExEq { friend bool operator==(ExEq, ExEq) = delete; };

template <std::equality_comparable T> bool same(const T& a, const T& b) { return a == b; }
template <class T, class U> requires std::equality_comparable_with<T, U> bool same2(const T& a, const U& b) { return a == b; }

int main() {
  Eq e1{1}, e2{1}, e3{2};
  std::cout << "use=" << same(e1, e2) << ',' << same(e1, e3) << ',' << same(1, 1) << ',' << same2(1, 1L)
            << "|ec=" << std::equality_comparable<int> << std::equality_comparable<double>
            << std::equality_comparable<Eq> << std::equality_comparable<OnlyEq>
            << std::equality_comparable<NonBoolRes> << std::equality_comparable<NoEq>
            << std::equality_comparable<ExEq> << std::equality_comparable<int*> << std::equality_comparable<void*>
            << std::equality_comparable<int&> << std::equality_comparable<const int>
            << std::equality_comparable<std::string> << std::equality_comparable<void>
            << "|ew=" << std::equality_comparable_with<int, int> << std::equality_comparable_with<int, long>
            << std::equality_comparable_with<int, double> << std::equality_comparable_with<int*, void*>
            << std::equality_comparable_with<std::string, const char*> << std::equality_comparable_with<int*, long*>
            << "|st=" << (std::equality_comparable<Eq> == (requires(Eq a, Eq b) { {a == b} -> std::convertible_to<bool>; {b == a} -> std::convertible_to<bool>; }))
            << '\n';
  return 0;
}
