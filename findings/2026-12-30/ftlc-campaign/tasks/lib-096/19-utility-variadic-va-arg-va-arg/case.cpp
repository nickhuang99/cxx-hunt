#include <cstdarg>
#include <cstdio>
int sum(int n, ...) { va_list ap; va_start(ap, n); int s = 0; for (int i = 0; i < n; ++i) s += va_arg(ap, int); va_end(ap); return s; }
int main() {
    va_list ap; va_list copy;
    int a = sum(3, 1, 2, 3);
    (void)ap; (void)copy;
    std::printf("sum=%d\n", a);
    return 0;
}
