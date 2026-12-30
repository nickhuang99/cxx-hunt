// std::scoped_allocator_adaptor (C++17: default template arg T=void style members + deduction guide) — <scoped_allocator>
// why: propagates stateful allocators into nested containers (vector of vectors of strings ...);
// the whole point of the adaptor is that inner containers are CONSTRUCTED with the inner allocator.
#include <scoped_allocator>
#include <vector>
#include <string>
#include <cstdio>
#include <type_traits>
int main() {
  using Inner = std::allocator<int>;
  using Outer = std::allocator<int>;
  using SAA = std::scoped_allocator_adaptor<Outer, Inner>;
  SAA saa;
  (void)saa.outer_allocator();
  (void)saa.inner_allocator();
  // multilevel container: vector<vector<int>> with scoped allocator (allocator propagation into the element)
  using VecAlloc = std::scoped_allocator_adaptor<std::allocator<std::vector<int>>>;
  std::vector<std::vector<int>, VecAlloc> v;
  v.emplace_back();
  v.back().push_back(1);
  v.back().push_back(2);
  printf("nested size=%zu inner=%zu\n", v.size(), v[0].size());
  // vector<string> with scoped allocator
  std::vector<std::string, std::scoped_allocator_adaptor<std::allocator<std::string>>> vs;
  vs.emplace_back("abc");
  printf("str=%s size=%zu\n", vs[0].c_str(), vs[0].size());
  // uses_allocator trait (required for the adaptor to propagate)
  static_assert(std::uses_allocator<std::vector<int>, SAA>::value, "uses_allocator");
  // rebind
  static_assert(std::is_same<typename SAA::rebind<int>::other, SAA>::value, "rebind");
  printf("ok\n");
  return 0;
}
