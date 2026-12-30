// std::owner_less (C++17: primary template gets default T=void + owner_less<void> specialization)
// why: owner-based (not value-based) mixed-type ordering of shared_ptr/weak_ptr for associative containers.
#include <memory>
#include <map>
#include <set>
#include <cstdio>
#include <type_traits>
int main() {
  auto a = std::make_shared<int>(1);
  auto b = std::make_shared<int>(2);
  std::weak_ptr<int> wa = a, wb = b;
  std::owner_less<> lo;            // C++17: owner_less<void> via default template argument
  std::owner_less<std::shared_ptr<int>> ls;
  std::owner_less<std::weak_ptr<int>> lw;
  // mixed-type comparison (owner_less<void>)
  int ab = lo(a, b) ? 1 : 0, ba = lo(b, a) ? 1 : 0;
  int a_wa = lo(a, wa) ? 1 : 0, wa_a = lo(wa, a) ? 1 : 0;  // same owner -> neither less
  // aliasing pointer: same owner, different get() -> equivalent under owner_less
  auto alias = std::shared_ptr<int>(a, a.get());
  int alias_eq = (!lo(a, alias) && !lo(alias, a)) ? 1 : 0;
  printf("mixed_antisym=%d self_equiv=%d alias_equiv=%d\n",
         (ab + ba == 1) ? 1 : 0, (a_wa + wa_a == 0) ? 1 : 0, alias_eq);
  printf("s_ab=%d w_ab=%d same_as=%d\n", ls(a, b) ? 1 : 0, lw(wa, wb) ? 1 : 0,
         (ls(a, b) == lw(wa, wb)) ? 1 : 0);
  std::map<std::weak_ptr<int>, int, std::owner_less<>> m;
  m[wa] = 10; m[wb] = 20; m[a] = 11; // operator[] with shared_ptr key (mixed lookup via transparent owner_less<void>)
  printf("map=%zu v=%d\n", m.size(), m[wa]);
  static_assert(std::is_same<std::owner_less<>, std::owner_less<void>>::value, "default template argument");
  static_assert(std::is_same<std::owner_less<void>::is_transparent, void>::value, "transparent");
  return 0;
}
