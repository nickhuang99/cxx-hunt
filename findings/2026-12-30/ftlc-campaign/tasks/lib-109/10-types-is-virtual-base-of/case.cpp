#include <type_traits>
#include <cstdio>
struct V{}; struct A : virtual V{}; struct B : A{};
int main(){ std::printf("%d %d\n", (int)std::is_virtual_base_of_v<V,B>, (int)std::is_virtual_base_of_v<A,B>); }
