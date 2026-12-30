#include <concepts>
#include <cstdio>
int main(){ std::printf("int=%d sames=%d\n", (int)std::integral<int>, (int)std::same_as<int,int>); }
