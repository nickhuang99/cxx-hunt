// clang 23.1.7 combination limit probe: libstdc++16 gates
// std::is_pointer_interconvertible_with_class / std::is_corresponding_member on
// __has_builtin(__builtin_is_*). This clang (23.1.7, built without those
// builtins) reports 0 for both, gcc 16 and ftlc report 1.
#include <cstdio>
int main() {
  printf("layout=%d corr=%d picwc=%d\n",
         (int)__has_builtin(__builtin_is_layout_compatible),
         (int)__has_builtin(__builtin_is_corresponding_member),
         (int)__has_builtin(__builtin_is_pointer_interconvertible_with_class));
}
