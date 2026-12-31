#include <concepts>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)std::constructible_from<int, int>, (int)std::default_initializable<int>); }
