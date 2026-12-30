__attribute__((noinline)) unsigned f(unsigned x, unsigned z, int b) {
  unsigned amt = 32, r;
  do {
    int big = (x > 31) ^ (amt != 32);
    r = big ? x >> amt : 0;
    amt = (z << 1) + z * -2u + 32;
  } while (b);
  return r;
}
