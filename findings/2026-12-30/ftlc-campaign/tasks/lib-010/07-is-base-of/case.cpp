#include <type_traits>
#include <cstdio>
struct B{}; struct D : B{}; struct V : virtual B{};
int main(){ printf("%d %d %d\n", (int)std::is_base_of_v<B,D>, (int)std::is_base_of_v<D,B>, (int)std::is_base_of_v<B,V>); }
