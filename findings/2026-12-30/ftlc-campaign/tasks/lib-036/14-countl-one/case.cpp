#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::countl_one(0x80000000u), std::countl_one(0u), std::countl_one<unsigned char>(0x0f)); }
