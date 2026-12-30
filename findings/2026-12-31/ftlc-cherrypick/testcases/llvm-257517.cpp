union U { unsigned char c; unsigned _BitInt(1) b; };
__attribute__((noinline)) int g(union U *p) { return p->b; }
__attribute__((noinline)) int f(union U *p) { return p->b == 0; }
int main(void)
{
  union U u;
  u.c = 0xfe;
  __builtin_printf("%d %d\n", g(&u), f(&u));
  return 0;
}
