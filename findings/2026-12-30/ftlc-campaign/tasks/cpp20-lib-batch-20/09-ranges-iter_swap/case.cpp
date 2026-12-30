#include <iterator>
#include <vector>
#include <iostream>
#include <string>
#include <memory>
#include <algorithm>
namespace my {
  struct It {
    int* p;
    using value_type = int; using difference_type = long;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    bool operator==(const It& o) const { return p == o.p; }
  };
  // ADL customization point: ranges::iter_swap must call this, not std::swap
  int custom_calls = 0;
  void iter_swap(It a, It b) { ++custom_calls; std::swap(*a.p, *b.p); }
}
int main(){
  std::vector<std::string> v{"a", "b", "c"};
  std::ranges::iter_swap(v.begin(), v.begin() + 2);
  std::cout << "str=" << v[0] << v[1] << v[2] << "|";
  // proxy reference: vector<bool>
  std::vector<bool> b{true, false};
  std::ranges::iter_swap(b.begin(), b.begin() + 1);
  std::cout << "bits=" << b[0] << b[1] << "|";
  // move-only value type
  std::vector<std::unique_ptr<int>> u;
  u.push_back(std::make_unique<int>(1));
  u.push_back(std::make_unique<int>(2));
  std::ranges::iter_swap(u.begin(), u.begin() + 1);
  std::cout << "mo=" << *u[0] << *u[1] << "|";
  // ADL customization
  int arr[2] = {3, 4};
  my::It i1{arr}, i2{arr + 1};
  std::ranges::iter_swap(i1, i2);
  std::cout << "adl=" << my::custom_calls << "," << arr[0] << arr[1] << "|";
  // boundary: same iterator is a no-op
  std::ranges::iter_swap(v.begin(), v.begin());
  std::cout << "self=" << v[0] << "|";
  // ranges::iter_swap on a range's begin/end-1 through a view
  std::ranges::iter_swap(std::ranges::begin(v), std::ranges::prev(std::ranges::end(v)));
  std::cout << "view=" << v[0] << v[2] << "|";
  std::cout << "\n";
}
