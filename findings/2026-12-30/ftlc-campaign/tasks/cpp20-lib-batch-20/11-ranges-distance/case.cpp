#include <iterator>
#include <vector>
#include <forward_list>
#include <iostream>
#include <list>
#include <ranges>
int main(){
  std::vector<int> v{1, 2, 3, 4, 5};
  // sized range: constant time path
  std::cout << "vec=" << std::ranges::distance(v) << "|";
  std::cout << "it=" << std::ranges::distance(v.begin(), v.end()) << "|";
  // non-sized: forward_list walks linearly
  std::forward_list<int> f{1, 2, 3};
  std::cout << "fl=" << std::ranges::distance(f.begin(), f.end()) << "|";
  // list with predicated count? ranges::distance has no predicate; use subrange with sentinel
  std::list<int> l{1, 2, 3, 4};
  std::cout << "list=" << std::ranges::distance(l.begin(), l.end()) << "|";
  // different iterator/sentinel types (bound sentinel)
  struct Sentinel { int* end; bool operator==(const int* p) const { return p == end; } };
  int arr[6] = {0, 1, 2, 3, 4, 5};
  std::cout << "sent=" << std::ranges::distance(arr, Sentinel{arr + 4}) << "|";
  // boundary: empty range
  std::vector<int> e;
  std::cout << "empty=" << std::ranges::distance(e) << "|";
  // boundary: negative difference from reversed subrange
  std::cout << "sub=" << std::ranges::distance(v.begin() + 3, v.begin()) << "|";
  std::cout << "\n";
}
