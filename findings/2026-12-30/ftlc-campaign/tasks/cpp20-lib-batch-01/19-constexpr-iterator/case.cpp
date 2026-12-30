#include <array>
#include <string_view>
#include <cstdio>
constexpr int sum_arr() {
  std::array<int, 4> a{1, 2, 3, 4};
  int s = 0;
  for (auto it = a.begin(); it != a.end(); ++it) s += *it;
  return s;
}
constexpr int sum_sv() {
  std::string_view sv = "abc";
  int n = 0;
  for (auto it = sv.begin(); it != sv.end(); ++it) n += *it;
  return n;
}
int main() {
  constexpr int s = sum_arr();
  constexpr int v = sum_sv();
  printf("arr=%d sv=%d\n", s, v);
  return 0;
}
