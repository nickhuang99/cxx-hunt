#include <stdio.h>

typedef unsigned _BitInt(4) v8i4 __attribute__((ext_vector_type(8)));
typedef unsigned _BitInt(4) v4i4 __attribute__((ext_vector_type(4)));
typedef unsigned _BitInt(4) v1i4 __attribute__((ext_vector_type(1)));

__attribute__((noinline))
v8i4 addv8(v8i4 a, v8i4 b) { return a + b; }

__attribute__((noinline))
v4i4 addv4(v4i4 a, v4i4 b) { return a + b; }

__attribute__((noinline))
v8i4 addv8_ptr(volatile v8i4 *a, volatile v8i4 *b) { return *a + *b; }

__attribute__((noinline))
v1i4 addv1_ptr(volatile v1i4 *a, volatile v1i4 *b) { return *a + *b; }

__attribute__((noinline))
void addv8_ptr_ret(volatile v8i4 *a, volatile v8i4 *b, volatile v8i4 *out) {
  *out = *a + *b;
}

__attribute__((noinline))
void addv4_ptr_ret(volatile v4i4 *a, volatile v4i4 *b, volatile v4i4 *out) {
  *out = *a + *b;
}

int main(void) {
  v8i4 av8 = {1, 2, 3, 4, 5, 6, 7, 8};
  v8i4 bv8 = {1, 1, 1, 1, 1, 1, 1, 1};
  v4i4 av4 = {1, 2, 3, 4};
  v4i4 bv4 = {1, 1, 1, 1};

  v8i4 cv8 = addv8(av8, bv8);
  v4i4 cv4 = addv4(av4, bv4);
  printf("by-val:  sizeof(v8i4)=%zu cv8={%d,%d,%d,%d,%d,%d,%d,%d}\n",
         sizeof(v8i4), (int)cv8[0], (int)cv8[1], (int)cv8[2], (int)cv8[3],
         (int)cv8[4], (int)cv8[5], (int)cv8[6], (int)cv8[7]);
  printf("by-val:  sizeof(v4i4)=%zu cv4={%d,%d,%d,%d}\n", sizeof(v4i4),
         (int)cv4[0], (int)cv4[1], (int)cv4[2], (int)cv4[3]);

  v8i4 av8_2 = {5, 2, 3, 4, 5, 6, 7, 8};
  v8i4 bv8_2 = {5, 1, 1, 1, 1, 1, 1, 1};
  v1i4 av1_2 = {5};
  v1i4 bv1_2 = {5};
  v8i4 cv8_2 = addv8_ptr(&av8_2, &bv8_2);
  v1i4 cv1_2 = addv1_ptr(&av1_2, &bv1_2);
  printf("ptr-in:  cv8_2[0]=%d cv1_2[0]=%d\n", (int)cv8_2[0], (int)cv1_2[0]);

  addv8_ptr_ret(&av8, &bv8, &cv8);
  addv4_ptr_ret(&av4, &bv4, &cv4);
  printf("ptr-out: cv8={%d,%d,%d,%d,%d,%d,%d,%d}\n", (int)cv8[0], (int)cv8[1],
         (int)cv8[2], (int)cv8[3], (int)cv8[4], (int)cv8[5], (int)cv8[6],
         (int)cv8[7]);
  printf("ptr-out: cv4={%d,%d,%d,%d}\n", (int)cv4[0], (int)cv4[1],
         (int)cv4[2], (int)cv4[3]);
  return 0;
}
