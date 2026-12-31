#include <cstdarg>
#include <cstdio>
static int show(char* buf, std::size_t n, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    int r = std::vsnprintf(buf, n, fmt, ap);
    va_end(ap);
    return r;
}
int main() {
    char buf[8];
    int r = show(buf, sizeof buf, "%d-%s", 12, "abcd");
    std::printf("r=%d buf=%s\n", r, buf);
    return 0;
}
