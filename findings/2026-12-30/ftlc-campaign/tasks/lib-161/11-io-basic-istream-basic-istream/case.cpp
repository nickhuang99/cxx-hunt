#include <sstream>
#include <cstdio>
struct D : std::istream {
    D() : std::istream(0) {}
    ~D() { std::printf("dtor\n"); }
};
int main() {
    std::printf("start\n");
    { std::istringstream s("x"); }
    std::printf("end\n");
    return 0;
}
