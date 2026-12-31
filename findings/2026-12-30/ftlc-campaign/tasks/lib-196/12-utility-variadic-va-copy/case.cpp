#include <cstdarg>
#include <cstdio>
void copyv(int n, ...) {
  va_list ap, ap2;
  va_start(ap, n);
  va_copy(ap2, ap);
  int a = va_arg(ap, int);
  int b = va_arg(ap2, int);
  std::printf("%d %d\n", a, b);
  va_end(ap);
  va_end(ap2);
}
int main() {
  copyv(2, 8, 9);
  return 0;
}
