#include <cstdarg>
#include <cstdio>
static int do_scan(const char* s, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    int r = std::vsscanf(s, fmt, ap);
    va_end(ap);
    return r;
}
int main() {
    int v = 0; char c = 0;
    int r = do_scan("42 x", "%d %c", &v, &c);
    std::printf("r=%d v=%d c=%c\n", r, v, c);
    return 0;
}
