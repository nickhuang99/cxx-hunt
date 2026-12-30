#include <scoped_allocator>
#include <memory>
#include <vector>
#include <string>
#include <type_traits>
#include <cstdio>
int main(){
  // [allocator.adaptor.syn] P0433R2 deduction guide:
  //   template<class OuterAlloc, class... InnerAllocs>
  //   scoped_allocator_adaptor(OuterAlloc, InnerAllocs...)
  //     -> scoped_allocator_adaptor<OuterAlloc, InnerAllocs...>;
  std::scoped_allocator_adaptor sa{std::allocator<int>()};
  static_assert(std::is_same<decltype(sa), std::scoped_allocator_adaptor<std::allocator<int>>>::value, "outer only");
  std::scoped_allocator_adaptor sa2{std::allocator<std::vector<std::string>>(), std::allocator<std::string>(), std::allocator<char>()};
  static_assert(std::is_same<decltype(sa2),
      std::scoped_allocator_adaptor<std::allocator<std::vector<std::string>>, std::allocator<std::string>, std::allocator<char>>>::value, "outer + 2 inner");
  using SA = std::scoped_allocator_adaptor<std::allocator<int>>;
  std::vector<int, SA> v(sa);
  v.push_back(3); v.push_back(5);
  printf("ok %d %d %d outer_eq=%d inner_eq=%d\n",
         (int)sizeof(sa), (int)sizeof(sa2), (int)v.size(),
         (int)(sa.outer_allocator() == std::allocator<int>()),
         (int)(sa2.inner_allocator().outer_allocator() == std::allocator<std::string>()));
  return 0;
}
