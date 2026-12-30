int printf(const char *, ...);
__attribute__((noinline)) int f(unsigned char c) {
  return ((double)c + 0x1p40) * 0x1p25 > 1.0;
}

int main(void) {
  volatile unsigned char zero = 0, one = 1;
  int a = f(zero), b = f(one);
  printf("%d %d\n", a, b);
  return 0;
}
