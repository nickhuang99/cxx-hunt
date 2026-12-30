// P1048R1 boundary: plain enum with fixed underlying type is NOT scoped
#include <type_traits>
#include <cstdio>
enum Fixed : int { F = 1 };
int main() { std::printf("%d\n", (int)std::is_scoped_enum_v<Fixed>); }
