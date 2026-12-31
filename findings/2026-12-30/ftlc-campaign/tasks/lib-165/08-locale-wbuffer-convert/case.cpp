#include <locale>
#include <codecvt>
#include <sstream>
#include <cstdio>
int main() {
    std::stringbuf sb("hello");
    std::wbuffer_convert<std::codecvt_utf8<wchar_t> > wb(&sb);
    std::wistream in(&wb);
    wchar_t c = 0;
    in >> c;
    std::printf("c=%d ok=%d\n", (int)c, (int)in.good());
    return 0;
}
