#include <functional>
#include <cstdio>
int main() {
    std::logical_or<void> o;
    std::printf("a=%d b=%d c=%d\n", (int)o(true, false), (int)o(0, 0), (int)o(0, 3));
    return 0;
}
