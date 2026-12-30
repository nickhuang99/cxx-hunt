#include <sstream>
#include <cstdio>
struct D : std::istream {
    D() : std::istream(0) {}
    void assign(std::istream&& o) { static_cast<std::istream&>(*this).operator=(std::move(o)); }
};
int main() {
    std::stringstream a;
    a << "12";
    D d;
    d.assign(std::move(static_cast<std::istream&>(a)));
    std::printf("ok=%d\n", (int)d.good());
    return 0;
}
