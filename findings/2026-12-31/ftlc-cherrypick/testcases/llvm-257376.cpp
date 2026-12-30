#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <asm/prctl.h>
#include <stdio.h>
#define GSD 0x100000000000ull

struct P { char c; long long l; };

__attribute__((noinline)) void f(__seg_gs struct P *p) { __builtin_clear_padding(p); }

static struct P x;

int main(void) {
  memset(&x, 0xff, sizeof x);
  x.c = 1; x.l = 2;
  if (syscall(SYS_arch_prctl, ARCH_SET_GS, GSD))
    return 2;
  f((__seg_gs struct P *)((uintptr_t)&x - GSD));
  unsigned char b[sizeof x];
  memcpy(b, &x, sizeof x);
  for (unsigned i = 1; i < 8; i++)
    if (b[i] != 0) { printf("padding byte %u = %d\n", i, b[i]); return 1; }
  printf("ok\n");
  return 0;
}
