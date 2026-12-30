// [class.protected] 11.4/1: a protected member may only be accessed through an object of the
// derived class (or a class derived from it), not through a base-typed glvalue.
// gcc/clang reject; ftlc accepts.
#include <sstream>
#include <cstdio>
struct D : std::istream {
    D() : std::istream(0) {}
    void assign(std::istream&& o) { static_cast<std::istream&>(*this) = std::move(o); }
};
int main() {
    std::istringstream a("1");
    D d;
    d.assign(std::move(a));
    std::printf("ok=%d\n", (int)d.good());
    return 0;
}
