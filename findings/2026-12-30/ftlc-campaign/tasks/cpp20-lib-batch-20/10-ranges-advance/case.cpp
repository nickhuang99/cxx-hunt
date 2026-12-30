#include <iterator>
#include <vector>
#include <forward_list>
#include <iostream>
#include <ranges>
int main(){
  std::vector<int> v{10, 20, 30, 40, 50};
  auto it = v.begin();
  std::ranges::advance(it, 3);
  std::cout << "pos=" << *it << "|";
  std::ranges::advance(it, -2);
  std::cout << "neg=" << *it << "|";
  // boundary: advance clamps at the bound (input/forward iterator must stop at bound)
  auto f = std::forward_list<int>{1, 2, 3};
  auto fit = f.begin();
  auto ret = std::ranges::advance(fit, 10, f.end());
  std::cout << "bound=" << (fit == f.end()) << ",|";
  // boundary: negative n from begin clamps to begin
  auto vit = v.begin();
  std::ranges::advance(vit, -5);
  std::cout << "clamp=" << (vit == v.begin()) << "|";
  // boundary: advance to a sentinel returns the iterator equal to the sentinel
  auto sit = v.begin();
  std::ranges::advance(sit, v.end());
  std::cout << "sent=" << (sit == v.end()) << "|";
  // boundary: constexpr-ness on a raw array
  static constexpr int arr[4] = {1, 2, 3, 4};
  constexpr const int* p = []{
    const int* q = arr;
    std::ranges::advance(q, 2);
    return q;
  }();
  static_assert(*p == 3);
  std::cout << "cxp=" << *p << "|";
  std::cout << "\n";
}
