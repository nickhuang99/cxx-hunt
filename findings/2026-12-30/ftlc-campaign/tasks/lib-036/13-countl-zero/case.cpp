#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::countl_zero(1u), std::countl_zero(0u), std::countl_zero<unsigned char>(0x80)); }
