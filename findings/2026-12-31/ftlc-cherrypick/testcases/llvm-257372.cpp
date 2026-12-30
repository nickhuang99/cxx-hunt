#include <stdlib.h>
struct G { int n; int p[] __attribute__((counted_by(n))); };
static void *alloc_g(int n) {
  void *m = malloc(sizeof(struct G) + n * sizeof(int));
  if (m)
    *__builtin_counted_by_ref(((struct G *)m)->p) = n;
  return m;
}
int main(void) { struct G *g = alloc_g(4); return g ? g->n - 4 : 1; }
