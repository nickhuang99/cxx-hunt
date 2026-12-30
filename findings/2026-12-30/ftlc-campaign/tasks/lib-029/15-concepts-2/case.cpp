#include <concepts>
#include <cstdio>
struct B {}; struct D : B {};
int main(){ std::printf("derived=%d conv=%d\n", (int)std::derived_from<D,B>, (int)std::convertible_to<int,long>); }
