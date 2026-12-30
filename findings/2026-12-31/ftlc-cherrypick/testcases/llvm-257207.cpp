/*AB*/
__attribute__((noinline)) int vi(int x) { volatile int v = x; return v; }
int main(void) {
  float a[] = { vi(3),
#embed __FILE__ limit(5)
  };
  __builtin_printf("%d %d %d %d %d %d\n", (int)a[0], (int)a[1], (int)a[2], (int)a[3], (int)a[4], (int)a[5]);
  return a[5] != 42;
}
