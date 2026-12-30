// P1206R7 [container.requirements] set/multiset/map/multimap range constructors:
//   set(from_range_t, R&& rg, const Compare& comp = Compare(), const Allocator& alloc = Allocator());   (12)
//   set(from_range_t, R&& rg, const Allocator& alloc);                                                  (13)
// ftlc map_set.hpp:1270/1273 provides only (from_range, R&&, const allocator_type&) and
// (from_range, R&&, const Cmp& = Cmp()) -- the (from_range, R&&, Cmp, Alloc) 4-arg form is missing.
#include <set>
#include <vector>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> src{3, 1, 2};
  std::set<int> c(std::from_range, src, std::less<int>{}, std::allocator<int>{});
  std::printf("%zu\n", c.size());
}
