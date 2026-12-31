#include <concepts>
#include <cstdio>
int main(){ std::printf("%d %d\n", (int)std::convertible_to<int,long>, (int)std::convertible_to<int,int*>); }
