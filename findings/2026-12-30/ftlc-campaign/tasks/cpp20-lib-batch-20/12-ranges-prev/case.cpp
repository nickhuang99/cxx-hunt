#include <iterator>
#include <vector>
#include <forward_list>
#include <iostream>
#include <ranges>
#include <list>
int main(){
  std::vector<int> v{10, 20, 30, 40};
  std::cout << "p1=" << *std::ranges::prev(v.end()) << "|";
  std::cout << "p2=" << *std::ranges::prev(v.end(), 2) << "|";
  // boundary: with a bound
  std::cout << "pb=" << *std::ranges::prev(v.end(), 3, v.begin()) << "|";
  // boundary: n clamps at bound (must not go before it)
  auto r = std::ranges::prev(v.end(), 1, v.begin());
  std::cout << "cl=" << *r << "|";
  auto r2 = std::ranges::prev(v.end(), 100, v.begin() + 1);
  std::cout << "cl2=" << *r2 << "|";
  // negative n advances forward from i
  std::cout << "neg=" << *std::ranges::prev(v.begin(), -2) << "|";
  // bidirectional non-random-access: std::list
  std::list<int> l{1, 2, 3};
  std::cout << "list=" << *std::ranges::prev(l.end(), 2) << "|";
  // boundary: constexpr on array
  static constexpr int arr[4] = {1, 2, 3, 4};
  constexpr const int* q = std::ranges::prev(arr + 3, 1);
  static_assert(*q == 3);
  std::cout << "cxp=" << *q << "|";
  std::cout << "\n";
}
