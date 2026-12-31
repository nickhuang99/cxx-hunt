#include <new>
#include <cstdio>
int main() {
    std::printf("positive=%d\n", (int)(std::hardware_destructive_interference_size > 0));
    return 0;
}
