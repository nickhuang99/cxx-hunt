#include <cstdarg>
#include <cwchar>
#include <cstdio>
static int do_scan(const wchar_t* s, const wchar_t* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    int r = std::vswscanf(s, fmt, ap);
    va_end(ap);
    return r;
}
int main() {
    int v = 0;
    int r = do_scan(L"9", L"%d", &v);
    std::printf("r=%d v=%d\n", r, v);
    return 0;
}
