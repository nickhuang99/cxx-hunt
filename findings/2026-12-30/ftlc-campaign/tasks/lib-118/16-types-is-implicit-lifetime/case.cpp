#include <type_traits>
#include <cstdio>
struct T { int x; };
int main(){ std::printf("%d %d\n", (int)std::is_implicit_lifetime_v<T>, (int)std::is_implicit_lifetime_v<int>); }
