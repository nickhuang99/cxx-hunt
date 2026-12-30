// N1984: auto type specifier (C++11)
// Why: `auto` lets the compiler deduce a variable's type from its initializer,
// removing verbose iterator/spell-out boilerplate; [dcl.spec.auto].
#include <vector>
#include <type_traits>
#include <cstdio>
auto ret_int() -> int { return 3; }   // trailing return type with auto
template<class T> auto twice(T x) -> T { return x + x; }
int main(){
  std::vector<int> v; v.push_back(1); v.push_back(2); v.push_back(3);
  auto it = v.begin();                   // iterator type deduced
  int sum = 0; for (auto x : v) sum += x;
  const auto ci = 5;
  auto& r = sum; r += 1;
  static_assert(std::is_same<decltype(ci), const int>::value, "const kept");
  static_assert(std::is_same<decltype(it), std::vector<int>::iterator>::value, "iter type");
  std::printf("%d %d %d %d\n", sum, ret_int(), twice(21), (int)(it - v.begin()));
  return 0;
}
