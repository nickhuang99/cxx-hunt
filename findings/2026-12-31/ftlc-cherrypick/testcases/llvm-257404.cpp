struct S { char a, b, c; };
__attribute__((noinline))
void f(struct S *restrict d, struct S *restrict s, int *restrict c, int n) {
  for (int i = 0; i < n; i++)
    if (c[i]) {
      d[i].a = s[i].a;
      d[i].b = s[i].b;
      d[i].c = s[i].c;
    }
}
struct S d[64], s[64];
int c[64];
int main(void) {
  volatile long x = 0x1122334455667788, y = 0x1122334455667788;
  for (int i = 0; i < 64; i++)
    c[i] = 1;
  f(d, s, c, 64);
  __builtin_printf("%lx %lx\n", x, y);
  return 0;
}
