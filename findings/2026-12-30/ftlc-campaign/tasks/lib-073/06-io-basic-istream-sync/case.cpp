#include <sstream>
#include <cstdio>
int main() {
    std::istringstream s("abc");
    int r = s.sync();
    std::printf("r=%d\n", r);
    return 0;
}
