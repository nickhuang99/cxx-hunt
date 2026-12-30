#include <type_traits>
#include <cstdio>
enum E { a }; enum class S { b };
int main(){ printf("%d %d\n", (int)std::is_scoped_enum_v<E>, (int)std::is_scoped_enum_v<S>); }
