// 18-totally_ordered — std::totally_ordered<T> / totally_ordered_with<T,U> (ISO [concept.totallyordered])
// 引入动机：要求 <,<=,>,>= 四关系可用且结果可转为 bool（全序约束）。
// 穿透用例：约束模板 + 自定义比较/只提供 == 与 </指针/浮点边界。
#include <concepts>
#include <iostream>
#include <type_traits>
#include <string>

struct Cmp { int v; friend bool operator<(Cmp a, Cmp b) { return a.v < b.v; } friend bool operator==(Cmp a, Cmp b) { return a.v == b.v; } friend bool operator<=(Cmp a, Cmp b) { return a.v <= b.v; } friend bool operator>(Cmp a, Cmp b) { return a.v > b.v; } friend bool operator>=(Cmp a, Cmp b) { return a.v >= b.v; } };
struct NoCmp { int v; };
struct OnlyLt { int v; friend bool operator<(OnlyLt a, OnlyLt b) { return a.v < b.v; } friend bool operator==(OnlyLt a, OnlyLt b) { return a.v == b.v; } };

template <std::totally_ordered T> bool lt(const T& a, const T& b) { return a < b; }
template <class T, class U> requires std::totally_ordered_with<T, U> bool lt2(const T& a, const U& b) { return a < b; }

int main() {
  Cmp c1{1}, c2{2};
  std::cout << "use=" << lt(c1, c2) << ',' << lt(1, 2) << ',' << lt2(1, 2.0) << ',' << lt2(1L, 2)
            << "|to=" << std::totally_ordered<int> << std::totally_ordered<double>
            << std::totally_ordered<Cmp> << std::totally_ordered<OnlyLt> << std::totally_ordered<NoCmp>
            << std::totally_ordered<int*> << std::totally_ordered<void*>
            << std::totally_ordered<int&> << std::totally_ordered<const int>
            << std::totally_ordered<std::string> << std::totally_ordered<void>
            << "|tw=" << std::totally_ordered_with<int, int> << std::totally_ordered_with<int, long>
            << std::totally_ordered_with<int, double> << std::totally_ordered_with<int*, void*>
            << std::totally_ordered_with<std::string, std::string>
            << std::totally_ordered_with<OnlyLt, OnlyLt>
            << "|ptr=" << (Cmp{1} < Cmp{2}) << (c1 == c1)
            << '\n';
  return 0;
}
