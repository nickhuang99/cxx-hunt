// minimal repro: the whole point of scoped_allocator_adaptor is constructing INNER containers/elements
// with the inner allocator (uses-allocator construction, [allocator.adaptor.members] / cppreference
// memory/scoped_allocator_adaptor "if an element is itself a container, it uses the first inner allocator").
// gcc 16.2.0 / clang 23.1.7: compile + run, prints "1 1" / "abc"
// ftlc 0.5.5:      CC=1  error: no matching function for call to '__ftl_range_assign(std::vector<int>, std::vector<int>, const std::scoped_allocator_adaptor<std::allocator<std::vector<int>>>)'
#include <scoped_allocator>
#include <vector>
#include <string>
#include <cstdio>
int main() {
  std::vector<std::vector<int>,
      std::scoped_allocator_adaptor<std::allocator<std::vector<int>>>> vv;
  vv.emplace_back();
  vv.back().push_back(1);
  std::vector<std::string,
      std::scoped_allocator_adaptor<std::allocator<std::string>>> vs;
  vs.emplace_back("abc");
  printf("nested=%zu %zu str=%s size=%zu\n", vv.size(), vv[0].size(), vs[0].c_str(), vs[0].size());
  return 0;
}
