#include <sstream>
#include <cstdio>
struct D : std::ios {
    D() : std::ios(0) {}
    void do_swap(std::ios& other) { swap(other); }
};
int main() {
    std::stringstream a;
    a.setstate(std::ios::failbit);
    D d;
    d.do_swap(a);
    std::printf("d_fail=%d\n", (int)d.fail());
    return 0;
}
