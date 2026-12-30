#include <cstddef>
#include <cstdio>
int main() {
    std::size_t s = sizeof(int);
    std::printf("size=%d min=%d\n", (int)sizeof(std::size_t), (int)(s >= 4));
    return 0;
}
