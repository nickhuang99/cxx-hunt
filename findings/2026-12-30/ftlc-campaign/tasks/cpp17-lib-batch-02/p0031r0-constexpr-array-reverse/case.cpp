// P0031R0 — constexpr for std::reverse_iterator, std::move_iterator, std::array and range access
// ISO: [array.syn], [reverse.iterators], [iterator.range], [iterator.operations]; cppreference iterator/reverse_iterator.html, containers/array.html
#include <array>
#include <iterator>
#include <algorithm>
#include <cstdio>
constexpr int sum_arr(){
  std::array<int, 4> a{1, 2, 3, 4};
  int s = 0;
  for (int x : a) s += x;      // constexpr begin/end
  return s + (int)a.size();    // constexpr size
}
static_assert(sum_arr() == 14, "");
constexpr int rev_sum(){
  std::array<int, 3> a{10, 20, 30};
  auto r = std::make_reverse_iterator(a.end());
  auto e = std::make_reverse_iterator(a.begin());
  int s = 0;
  for (; r != e; ++r) s += *r;  // constexpr reverse_iterator
  return s;
}
static_assert(rev_sum() == 60, "");
constexpr int moved(){
  std::array<int, 2> a{4, 5};
  auto mi = std::make_move_iterator(a.begin());
  return *mi;
}
static_assert(moved() == 4, "");
constexpr int range_access(){
  constexpr std::array<int, 3> a{1, 2, 3};
  return *std::begin(a) + *(std::end(a) - 1) + (int)std::size(a) + (int)std::distance(std::begin(a), std::end(a));
}
static_assert(range_access() == 1 + 3 + 3 + 3, "");
constexpr int at_test(){
  std::array<int, 3> a{5, 6, 7};
  a[0] = 50;           // constexpr operator[]
  return a.at(1) + a.front() + a.back() + a[0];
}
static_assert(at_test() == 6 + 50 + 7 + 50, "");
int main(){
  std::array<int, 3> a{2, 1, 3};
  std::sort(a.begin(), a.end());
  std::printf("arr=%d %d %d sum=%d rev=%d moved=%d ra=%d at=%d\n", a[0], a[1], a[2], sum_arr(), rev_sum(), moved(), range_access(), at_test());
  return 0;
}
