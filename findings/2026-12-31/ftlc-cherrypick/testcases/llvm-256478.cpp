#include <riscv_vector.h>

vint32m1_t f(vint32m1_t a, size_t vl, int n) {
  for (int i = 0; i < n; i++) {
    asm volatile("csrwi vxrm, 0" ::: "vxrm");
    a = __riscv_vaadd_vv_i32m1(a, a, __RISCV_VXRM_RDN, vl);
  }
  return a;
}
