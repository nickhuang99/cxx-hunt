#include <sstream>
#include <cstdio>
struct D : std::istream {
    D() : std::istream(0) {}
    void do_swap(std::istream& o) { swap(o); }
};
int main() {
    std::istringstream a("1 2");
    std::istringstream b("3");
    D d;
    d.do_swap(static_cast<std::istream&>(a));
    std::printf("ok=%d\n", (int)d.good());
    return 0;
}
