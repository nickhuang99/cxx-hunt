typedef int v4i __attribute__((ext_vector_type(4)));
typedef short v4s __attribute__((ext_vector_type(4)));
typedef _Bool v4b __attribute__((ext_vector_type(4)));

int printf(const char *, ...);

short a[16], b[16];

int main(void) {
  v4b mask = {1, 1, 1, 1};
  v4i idx = {0, 1, 2, 3};
  v4s val = {10, 11, 12, 13};
  __builtin_masked_scatter(mask, idx, val, a);
  for (int i = 0; i < 8; i++)
    printf("%d ", a[i]);
  printf("\n");
  v4s got = __builtin_masked_gather(mask, idx, a);
  printf("%d %d %d %d\n", got[0], got[1], got[2], got[3]);
  return 0;
}
