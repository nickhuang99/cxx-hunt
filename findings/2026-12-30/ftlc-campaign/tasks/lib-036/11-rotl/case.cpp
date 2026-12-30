#include <bit>
#include <cstdio>
int main(){ printf("%u %u\n", std::rotl(0x80000001u, 1), std::rotl<unsigned char>(0x81, 1)); }
