#include <type_traits>
#include <cstdio>
union U{ int a; float b; };
constexpr U u{1};
int main(){ std::printf("%d\n", (int)std::is_within_lifetime(&u.a)); }
