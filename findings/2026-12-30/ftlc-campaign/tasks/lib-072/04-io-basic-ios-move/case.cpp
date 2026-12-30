#include <sstream>
#include <cstdio>
struct D : std::ios {
    D() : std::ios(0) {}
    void do_move(std::ios& other) { move(other); }
};
int main() {
    std::stringstream a;
    a.setstate(std::ios::eofbit);
    D d;
    d.do_move(a);
    std::printf("d_eof=%d\n", (int)d.eof());
    return 0;
}
