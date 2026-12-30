#include <type_traits>
#include <cstdio>
union U { int i; float f; };
constexpr U u{.i = 7};
int main(){ printf("iwl=%d\n", (int)std::is_within_lifetime(&u.i)); }
