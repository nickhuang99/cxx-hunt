typedef _Bool B128 __attribute__((ext_vector_type(128)));
typedef signed char I128 __attribute__((ext_vector_type(128)));

__attribute__((noinline, target("avx2"))) void f(unsigned __int128 m, I128 *o) {
  *o = __builtin_convertvector(__builtin_bit_cast(B128, m), I128);
}

int main(void) {
  unsigned __int128 m = ((unsigned __int128)0xfedcba9876543210ULL << 64) | 0x0123456789abcdefULL;
  I128 x;
  f(m, &x);
  for (int i = 0; i < 128; i++)
    if ((x[i] != 0) != (int)((m >> i) & 1))
      __builtin_abort();
  return 0;
}
