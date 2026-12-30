#include <fstream>
#include <cstdio>
int main() {
    std::ifstream a, b;
    a.swap(b);
    std::printf("open=%%d\n", (int)a.is_open());
    return 0;
}
