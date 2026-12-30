int printf(const char *, ...);

__attribute__((noinline)) unsigned f(float x, unsigned long idx) {
  unsigned short u = ((1UL << idx) & 32112) ? (unsigned short)x : 0;
  return u >> 15;
}

int main(void) {
  printf("%u\n", f(1e10f, 2));
  return 0;
}
