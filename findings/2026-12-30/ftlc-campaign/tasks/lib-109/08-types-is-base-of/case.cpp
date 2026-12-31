#include <type_traits>
#include <cstdio>
struct A{}; struct B : A{};
int main(){ std::printf("%d %d\n", (int)std::is_base_of_v<A,B>, (int)std::is_base_of_v<B,A>); }
