/* With -ffp-contract=off, -57.0 * 503599627370497.0 must be rounded before the
   subtraction. Correct output (gcc, clang -O0): -0x1.f3096650f1925p+54.
   clang -O3 prints ...926p+54: the optnone function n() gets llvm.fmuladd. */
int printf(const char *, ...);
static double m(void) { return -57.0; }
__attribute__((optnone, noinline)) double n(void) { return m() * 503599627370497.0 - 6411408346866781.0; }
int main(void) { printf("%a\n", n()); return 0; }
