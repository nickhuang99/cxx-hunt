#include <functional>
#include <cstdio>
int main() {
    std::logical_not<void> n;
    std::printf("a=%d b=%d\n", (int)n(true), (int)n(34));
    return 0;
}
