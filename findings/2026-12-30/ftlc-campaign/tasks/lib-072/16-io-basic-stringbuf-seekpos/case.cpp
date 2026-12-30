#include <sstream>
#include <cstdio>
int main() {
    std::stringbuf sb(std::string("hello"), std::ios::in | std::ios::out);
    typedef std::char_traits<char> T;
    std::streampos r = sb.pubseekpos(2, std::ios::in);
    int c = sb.sgetc();
    std::printf("r=%ld c=%d\n", (long)r, c);
    return 0;
}
