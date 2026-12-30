#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <asm/prctl.h>
#define GSD 0x100000000000ull

__attribute__((noinline)) long f(__seg_gs long *p) {
  return __atomic_fetch_and(p, ~4L, __ATOMIC_SEQ_CST) & 4;
}

static long x = 5;

int main(void) {
  if (syscall(SYS_arch_prctl, ARCH_SET_GS, GSD))
    return 2;
  long r = f((__seg_gs long *)((uintptr_t)&x - GSD));
  printf("%ld %ld\n", r, x);
  return 0;
}
