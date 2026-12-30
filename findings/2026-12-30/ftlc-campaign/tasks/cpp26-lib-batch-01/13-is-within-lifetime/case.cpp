#include <type_traits>
#include <cstdio>
int main(){
  union U { int i; float f; };
  constexpr U u{.i = 1};
  static_assert(std::is_within_lifetime(&u.i));
  static_assert(!std::is_within_lifetime(&u.f));
  std::printf("ok\n");
}
