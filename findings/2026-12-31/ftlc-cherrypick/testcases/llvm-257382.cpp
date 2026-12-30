#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <asm/prctl.h>
#define GSD 0x100000000000ull

static __int128 x = 5;

__attribute__((noinline)) __int128 load(__seg_gs __int128 *p) {
  return __atomic_load_n(p, __ATOMIC_SEQ_CST);
}

int main(void) {
  if (syscall(SYS_arch_prctl, ARCH_SET_GS, GSD))
    return 2;
  printf("%d\n", (int)load((__seg_gs __int128 *)((uintptr_t)&x - GSD)));
  return 0;
}
