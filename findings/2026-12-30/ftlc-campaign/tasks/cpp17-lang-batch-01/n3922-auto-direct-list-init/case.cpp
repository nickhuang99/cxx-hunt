// N3922 / DR11: New auto rules for direct-list-initialization (C++17)
// [dcl.type.auto.deduct] / [diff.cpp14.dcl.dcl] p2:
//   auto x1{1};    // was std::initializer_list<int>, now int
//   auto x2{1,2};  // was std::initializer_list<int>, now ill-formed
// cppreference: language/direct_initialization.html, language/auto.html (DR11)
#include <cstdio>
#include <type_traits>
#include <initializer_list>
int main(){
  auto i{42};
  auto l{7L};
  auto d{2.5};
  auto l2 = {1,2,3};                       // copy-list-init still initializer_list
  static_assert(std::is_same<decltype(i), int>::value, "auto{42} must be int (N3922)");
  static_assert(std::is_same<decltype(l), long>::value, "auto{7L} must be long");
  static_assert(std::is_same<decltype(d), double>::value, "auto{2.5} must be double");
  static_assert(std::is_same<decltype(l2), std::initializer_list<int>>::value, "auto x={..} stays initializer_list");
  std::printf("%d %ld %.1f %zu\n", i, l, d, l2.size());
  return 0;
}
