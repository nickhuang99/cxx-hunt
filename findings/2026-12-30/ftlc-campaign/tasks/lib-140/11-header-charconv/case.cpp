#include <charconv>
#include <cstdio>
#include <cstring>
int main() {
    char buf[16];
    auto r = std::to_chars(buf, buf + 16, 1234);
    *r.ptr = 0;
    int v = 0;
    const char* s = "5678";
    auto f = std::from_chars(s, s + 4, v);
    std::printf("t=%s v=%d ec=%d\n", buf, v, (int)f.ec);
    return 0;
}
