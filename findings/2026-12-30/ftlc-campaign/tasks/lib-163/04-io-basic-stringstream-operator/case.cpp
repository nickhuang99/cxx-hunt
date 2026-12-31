#include <sstream>
#include <cstdio>
int main() {
    std::stringstream a;
    a << "55";
    std::stringstream b;
    b = std::move(a);
    int v = 0;
    b >> v;
    std::printf("v=%d\n", v);
    return 0;
}
