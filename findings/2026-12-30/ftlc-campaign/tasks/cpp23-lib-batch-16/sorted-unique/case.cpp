#include <flat_set>
#include <flat_map>
#include <type_traits>
#include <cstdio>
int main(){
  static_assert(!std::is_convertible_v<int, std::sorted_unique_t>);
  static_assert(std::is_default_constructible_v<std::sorted_unique_t>);
  static_assert(std::is_copy_constructible_v<std::sorted_unique_t>);
  const void* p = &std::sorted_unique;
  std::flat_set<int> a(std::sorted_unique, std::vector<int>{1,3,5});
  std::flat_set<int> b(std::sorted_unique_t{}, std::vector<int>{1,3,5});
  std::flat_map<int,int> m(std::sorted_unique, std::vector<int>{1,2}, std::vector<int>{10,20});
  std::printf("eq=%d a=%zu m=%zu m0=%d p=%d\n", (int)(a==b), a.size(), m.size(), m.at(1), p!=nullptr);
}
