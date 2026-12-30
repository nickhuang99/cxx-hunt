#include <memory>
#include <cstdio>
#include <set>
#include <type_traits>
template <class F, class = void> struct has_trans : std::false_type {};
template <class F> struct has_trans<F, std::void_t<typename F::is_transparent>> : std::true_type {};
int main(){
  static_assert(has_trans<std::owner_less<void>>::value, "owner_less<void>::is_transparent");
  static_assert(std::is_same<std::owner_less<>, std::owner_less<void>>::value, "owner_less<> == owner_less<void>");
  auto a = std::make_shared<int>(1); auto b = std::make_shared<int>(2);
  std::shared_ptr<int> a2 = a;                     // shares ownership with a
  int s = 7; std::shared_ptr<int> alias(a, &s);    // aliasing ctor: same owner, different stored pointer
  std::weak_ptr<int> wa = a, wb = b, wa2 = a2;
  std::owner_less<void> ol;
  printf("sp-sp %d %d %d %d\n", (int)ol(a, a), (int)ol(a, b), (int)ol(a, a2), (int)ol(b, a));
  printf("sp-wp %d %d %d\n", (int)ol(a, wa), (int)ol(a, wb), (int)ol(a2, wa));
  printf("wp-sp %d %d\n", (int)ol(wa, a), (int)ol(wb, a));
  printf("wp-wp %d %d %d\n", (int)ol(wa, wa), (int)ol(wa, wb), (int)ol(wa, wa2));
  printf("alias_same_owner=%d %d\n", (int)ol(alias, a), (int)ol(a, alias));
  std::owner_less<std::shared_ptr<int>> olsp;
  std::owner_less<std::weak_ptr<int>> olwp;
  printf("typed %d %d %d %d\n", (int)olsp(a, b), (int)olsp(a, a2), (int)olwp(wa, wb), (int)olwp(wa, wa2));
  std::set<std::shared_ptr<int>, std::owner_less<>> st;
  st.insert(a); st.insert(b); st.insert(a2); st.insert(alias);
  printf("set_size=%zu\n", st.size());
  std::weak_ptr<int> e1, e2;
  printf("empty %d %d\n", (int)ol(e1, e2), (int)ol(a, e1));
  return 0;
}
