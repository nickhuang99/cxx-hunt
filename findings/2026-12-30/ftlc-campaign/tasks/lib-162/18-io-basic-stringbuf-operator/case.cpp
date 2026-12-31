#include <sstream>
#include <cstdio>
int main() {
    std::stringbuf a(std::ios::out);
    a.sputn("123", 3);
    std::stringbuf b;
    b = std::move(a);
    std::string s = b.str();
    std::printf("s=%s\n", s.c_str());
    return 0;
}
