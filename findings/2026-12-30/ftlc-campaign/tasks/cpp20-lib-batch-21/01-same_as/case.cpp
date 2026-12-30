// 01-same_as — std::same_as<T,U> (C++20, P0330R2-era library concept, ISO [concept.same])
// 穿透用例：约束模板 + 折叠 + 同型对称；边界：cv/ref/数组/函数/指针。
#include <concepts>
#include <iostream>
#include <type_traits>

template <class T, class... U> concept IsAnyOf = (std::same_as<T, U> || ...);
template <std::same_as<int> T> int only_int(T x) { return x + 1; }          // same_as<int, T> (等价约束)
template <class T, class U> requires std::same_as<T, U> T pick(T a, U b) { return a + b; }

struct S {};
int fn(int) { return 0; }

int main() {
  // 正例：真模板约束可用
  int r1 = only_int(41);
  long r2 = pick(1L, 2L);
  std::cout << "use=" << r1 << ',' << r2
            << "|any=" << IsAnyOf<int, char, int, double> << IsAnyOf<int, char, double>
            << "|same=" << std::same_as<int, int> << std::same_as<int, long>
            << std::same_as<int&, int> << std::same_as<int, const int>
            << std::same_as<const int, const int> << std::same_as<int&, const int&>
            << std::same_as<int[3], int[3]> << std::same_as<int[], int[3]>
            << std::same_as<int*, int* const> << std::same_as<int(int), int(int)>
            << std::same_as<int(*)(int), decltype(&fn)>
            << std::same_as<S, S> << std::same_as<S, int>
            << std::same_as<void, void> << std::same_as<void, const void>
            << "|st=" << (std::same_as<int, int> == std::is_same_v<int, int>)
            << (std::same_as<int&, const int&> == std::is_same_v<int&, const int&>)
            << '\n';
  return 0;
}
