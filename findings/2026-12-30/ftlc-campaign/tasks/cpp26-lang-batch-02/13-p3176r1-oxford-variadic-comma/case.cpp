// P3176R1: Oxford variadic comma — "T..." is deprecated in C++26, "T, ..." is the standard spelling
#include <cstdio>
#include <cstdarg>
void old_style(int...);
void new_style(int, ...);
int sum(int n, ...) {
    va_list ap; va_start(ap, n); int s = 0;
    for (int i = 0; i < n; ++i) s += va_arg(ap, int);
    va_end(ap); return s;
}
int main() { std::printf("%d\n", sum(3, 1, 2, 3)); return 0; }
