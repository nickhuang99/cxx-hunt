#include <array>
#include <cstdio>
#include <span>
#include <string_view>
constexpr int sum_arr() {
  std::array<int, 4> a{1, 2, 3, 4};
  int s = 0;
  for (auto it = a.begin(); it != a.end(); ++it) s += *it;
  return s;
}
constexpr int sv_second() {
  std::string_view sv = "xyz";
  return sv.begin()[1];
}
constexpr int span_sum() {
  int arr[3] = {1, 2, 3};
  std::span<int, 3> sp(arr);
  int s = 0;
  for (auto it = sp.begin(); it != sp.end(); ++it) s += *it;
  return s;
}
constexpr int arr_rbegin_val() {
  std::array<int, 3> a{4, 5, 6};
  auto it = a.end(); --it;
  return *it;
}
static_assert(sum_arr() == 10);
static_assert(sv_second() == 'y');
static_assert(span_sum() == 6);
static_assert(arr_rbegin_val() == 6);
int main() { printf("%d %d %d %d\n", sum_arr(), sv_second(), span_sum(), arr_rbegin_val()); }
