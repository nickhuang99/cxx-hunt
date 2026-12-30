#include <sstream>
#include <string>
#include <cstdio>
int main() {
    std::istringstream a("10 20 30");
    int x = 0;
    a >> x;
    std::istringstream b;
    b = std::move(a);
    int y = 0;
    b >> y;
    std::printf("x=%d y=%d\n", x, y);
    return 0;
}
