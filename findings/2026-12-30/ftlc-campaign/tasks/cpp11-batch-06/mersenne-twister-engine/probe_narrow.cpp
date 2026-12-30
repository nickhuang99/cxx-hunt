// known #1080 item 1: narrow unsigned word size for mersenne_twister_engine
#include <random>
#include <cstdio>
using E = std::mersenne_twister_engine<unsigned short, 8,3,2,3,0xb8,3,0xff,2,0xb8,3,0xe0,1,13>;
int main() { E e(257); printf("max=%u", unsigned(E::max())); for (int i=0;i<5;i++) printf(" %u", unsigned(e())); puts(""); return 0; }
