// std::common_reference_t<A, B> for two unrelated StandardLayout classes A, B:
// common_reference<A, B> has no member type → using common_reference_t is ill-formed.
// gcc 16.2.0 / clang 23.1.7 reject ("no type named 'type' in 'std::common_reference<A, B>'");
// ftlc 0.5.5 accepts and yields a 1-byte placeholder type (same root as closed #731 common_type_t<void,int>).
#include <type_traits>
#include <cstdio>
struct A { int a; };
struct B { int b; };
int main() {
  using R = std::common_reference_t<A, B>;
  printf("sizeof=%zu is_same_as_class=%d\n", sizeof(R), (int)std::is_same_v<R, A>);
  return 0;
}
