#include <sstream>
#include <cstdio>
struct D : std::iostream {
    D() : std::iostream(0) {}
    void assign(std::iostream&& o) { static_cast<std::iostream&>(*this).operator=(std::move(o)); }
};
int main() {
    std::stringstream a;
    a << "12";
    D d;
    d.assign(std::move(static_cast<std::iostream&>(a)));
    std::printf("ok=%d\n", (int)d.good());
    return 0;
}
