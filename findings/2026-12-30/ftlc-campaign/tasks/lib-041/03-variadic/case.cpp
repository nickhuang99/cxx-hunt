// Variadic functions (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/variadic.html
#include <cstdarg>
#include <cstdio>
int sum(int n, ...) { va_list ap; va_start(ap, n); int s=0; for (int i=0;i<n;i++) s += va_arg(ap, int); va_end(ap); return s; }
int main(){ printf("%d\n", sum(3, 1, 2, 3)); return 0; }
