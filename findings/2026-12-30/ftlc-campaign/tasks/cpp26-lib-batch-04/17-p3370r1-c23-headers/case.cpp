// P3370R1 Added new library headers from C23: <stdckdint.h>, <stdbit.h> (C++26)
#include <stdckdint.h>
#include <stdbit.h>
#include <cstdio>
#include <climits>
int main() {
  int r = 0;
  bool o = ckd_add(&r, INT_MAX, 1);
  unsigned z = stdc_leading_zeros(1u);
  std::printf("%d %d %u\n", (int)o, r, z);
}
