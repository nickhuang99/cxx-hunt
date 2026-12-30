struct S { long op; long x; };
void g(struct S *, long);
void h(struct S *, long);

void f(struct S *s, long n) {
  long x = s->x;
  if (s->op)
    [[clang::musttail]] return g(s, x);
  [[clang::musttail]] return h(s, x);
}
