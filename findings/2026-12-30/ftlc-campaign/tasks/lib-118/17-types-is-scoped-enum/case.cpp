#include <type_traits>
#include <cstdio>
enum E1 { A };
enum class E2 { B };
int main(){ std::printf("%d %d\n", (int)std::is_scoped_enum_v<E1>, (int)std::is_scoped_enum_v<E2>); }
