#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::popcount(0b1011u), std::popcount(0u), std::popcount<unsigned char>(0xff)); }
