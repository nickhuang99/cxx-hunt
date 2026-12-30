#include <fstream>
#include <utility>
#include <cstdio>
int main() {
    std::ofstream a, b;
    using std::swap;
    swap(a, b);
    std::printf("ok=%%d\n", (int)(!a.is_open() && !b.is_open()));
    return 0;
}
