#include <bit>
#include <cstdio>
int main(){ printf("%u %u\n", std::rotr(0x00000003u, 1), std::rotr<unsigned char>(0x03, 1)); }
