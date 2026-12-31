#include <utility>
#include <cstdio>
int main() {
    std::printf("a=%d b=%d c=%d d=%d\n",
        (int)std::in_range<int>(5u),
        (int)std::in_range<unsigned>(-1),
        (int)std::in_range<unsigned char>(255),
        (int)std::in_range<unsigned char>(256));
    return 0;
}
