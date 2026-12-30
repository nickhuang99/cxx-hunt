#include <setjmp.h>
#include <stdio.h>

struct S { int a[16]; };

static jmp_buf buf;
static int rounds;

__attribute__((noinline)) static void fill(struct S *p) {
  for (int i = 0; i < 16; i++)
    p->a[i] = 42;
}

__attribute__((noinline)) static void use(struct S *p) {
  printf("%d\n", p->a[0]);
  p->a[0] += 100;
}

__attribute__((noinline)) static void back(void) {
  if (rounds++ == 0)
    longjmp(buf, 1);
}

int main(void) {
  struct S s;
  fill(&s);
  setjmp(buf);
  struct S t = s;
  use(&t);
  back();
  return 0;
}
