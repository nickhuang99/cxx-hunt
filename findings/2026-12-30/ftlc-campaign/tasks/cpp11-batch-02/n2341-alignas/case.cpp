// N2341 alignas — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <cstddef>
#include <cstdint>

struct alignas(64) CacheLine { char c; };
struct Pair { char a; alignas(16) int b; char c; };
struct alignas(double) Dbl { char c; };
struct alignas(32) alignas(64) DoubleSpec { int x; };

alignas(32) char g_buf[64];
alignas(16) int g_int = 3;

int main() {
  char local alignas(64) [64] = {0};
  alignas(8) short s = 1;
  CacheLine cl; cl.c = 'x';
  Pair p; p.a = 1; p.b = 2; p.c = 3;
  Dbl d; d.c = 'y';
  DoubleSpec ds; ds.x = 4;
  printf("sizeof=%zu,%zu,%zu,%zu alignof=%zu,%zu,%zu,%zu\n",
         sizeof(CacheLine), sizeof(Pair), sizeof(Dbl), sizeof(DoubleSpec),
         alignof(CacheLine), alignof(Pair), alignof(Dbl), alignof(DoubleSpec));
  printf("addr_mod=%d,%d,%d,%d,%d\n",
         (int)((uintptr_t)&cl % 64), (int)((uintptr_t)&g_buf % 32),
         (int)((uintptr_t)&local % 64), (int)((uintptr_t)&p.b % 16),
         (int)((uintptr_t)&g_int % 16));
  printf("offsetof(Pair,b)=%zu offsetof(CacheLine,c)=%zu\n",
         offsetof(Pair, b), offsetof(CacheLine, c));
  printf("s=%d p=%d,%d,%d d=%c ds=%d\n", (int)s, p.a, p.b, p.c, d.c, ds.x);
  return 0;
}
