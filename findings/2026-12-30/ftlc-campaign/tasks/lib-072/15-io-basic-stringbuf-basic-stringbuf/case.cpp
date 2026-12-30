#include <sstream>
#include <string>
#include <cstdio>
int main() {
    std::stringbuf a;
    std::stringbuf b(std::ios::out);
    std::stringbuf c(std::string("abc"), std::ios::in | std::ios::out);
    int ch = c.sgetc();
    c.sputc('x');
    std::printf("ch=%d c=%s\n", ch, c.str().c_str());
    return 0;
}
