#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::countr_one(7u), std::countr_one(0u), std::countr_one<unsigned char>(0xf0)); }
