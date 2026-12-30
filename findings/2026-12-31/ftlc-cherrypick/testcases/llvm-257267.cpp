#include <stdint.h>
#include <stdio.h>

typedef uint32_t v2u32 __attribute__((vector_size(8)));

__attribute__((noinline))
v2u32 fold_shuffle_to_identity_miscompile(v2u32 u, v2u32 w, v2u32 *sink) {
  v2u32 p  = u - w;
  v2u32 u1 = __builtin_shufflevector(u, u, 1, 1);
  v2u32 w0 = __builtin_shufflevector(w, w, 0, 0);
  v2u32 r  = u1 - w0;
  v2u32 u0 = __builtin_shufflevector(u, u, 0, 0);
  v2u32 w1 = __builtin_shufflevector(w, w, 1, 1);
  v2u32 q  = u0 - w1;
  v2u32 c1 = p * p;
  v2u32 c2 = r * q;
  *sink = c1;
  return __builtin_shufflevector(c1, c2, 0, 2);
}

int main(void) {
  v2u32 u = {100u, 300u};
  v2u32 w = {10u, 20u};
  v2u32 sink = {0u, 0u};
  v2u32 res = fold_shuffle_to_identity_miscompile(u, w, &sink);
  printf("res = {%u, %u}, sink = {%u, %u} (expected res={8100, 23200})\n",
         res[0], res[1], sink[0], sink[1]);
  return (res[0] == 8100u && res[1] == 23200u) ? 0 : 1;
}
