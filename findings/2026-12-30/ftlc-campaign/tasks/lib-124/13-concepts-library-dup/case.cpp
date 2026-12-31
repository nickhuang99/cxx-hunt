#include <concepts>
#include <cstdio>
struct A{}; struct B : A {};
int main(){ std::printf("%d %d\n", (int)std::same_as<int,int>, (int)std::derived_from<B,A>); }
