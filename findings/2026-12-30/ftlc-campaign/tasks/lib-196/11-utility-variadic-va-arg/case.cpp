#include <cstdarg>
#include <cstdio>
int sum(int n, ...) {
  va_list ap;
  va_start(ap, n);
  int s = 0;
  for (int i = 0; i < n; ++i) s += va_arg(ap, int);
  va_end(ap);
  return s;
}
int main() {
  std::printf("%d\n", sum(3, 1, 2, 3));
  return sum(3, 1, 2, 3) == 6 ? 0 : 1;
}
