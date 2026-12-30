#include <iterator>
#include <vector>
#include <forward_list>
#include <iostream>
#include <ranges>
int main(){
  std::vector<int> v{10, 20, 30, 40};
  std::cout << "n1=" << *std::ranges::next(v.begin()) << "|";
  std::cout << "n2=" << *std::ranges::next(v.begin(), 2) << "|";
  // boundary: with a bound
  std::cout << "nb=" << *std::ranges::next(v.begin(), 2, v.end()) << "|";
  // boundary: n clamps at bound
  auto hit = std::ranges::next(v.begin(), 100, v.end());
  std::cout << "cl=" << (hit == v.end()) << "|";
  // negative n goes backward
  std::cout << "neg=" << *std::ranges::next(v.begin() + 3, -2) << "|";
  // forward-only iterator with bound
  std::forward_list<int> f{1, 2, 3};
  auto fit = std::ranges::next(f.begin(), 10, f.end());
  std::cout << "fl=" << (fit == f.end()) << "|";
  // boundary: constexpr on array
  static constexpr int arr[4] = {1, 2, 3, 4};
  constexpr const int* p = std::ranges::next(arr, 3);
  static_assert(*p == 4);
  std::cout << "cxp=" << *p << "|";
  std::cout << "\n";
}
