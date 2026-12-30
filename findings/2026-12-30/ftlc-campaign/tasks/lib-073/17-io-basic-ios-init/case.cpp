#include <sstream>
#include <cstdio>
struct I : std::ios {
    I(std::streambuf* b) { init(b); }
};
int main() {
    std::stringbuf sb("abc");
    I x(&sb);
    std::printf("good=%d rdbuf=%d\n", (int)x.good(), (int)(x.rdbuf() == &sb));
    return 0;
}
