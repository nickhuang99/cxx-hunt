#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::countr_zero(8u), std::countr_zero(0u), std::countr_zero<unsigned char>(0x10)); }
