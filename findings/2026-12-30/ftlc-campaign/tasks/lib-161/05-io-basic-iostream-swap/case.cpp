#include <sstream>
#include <cstdio>
struct D : std::iostream {
    D() : std::iostream(0) {}
    void do_swap(std::iostream& o) { swap(o); }
};
int main() {
    std::stringstream a, b;
    a << "1";
    D d;
    d.do_swap(static_cast<std::iostream&>(a));
    std::printf("ok=%d\n", (int)d.good());
    return 0;
}
