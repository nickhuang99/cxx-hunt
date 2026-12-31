#include <tuple>
#include <cstdio>
int main() {
    int a, b;
    std::tie(a, std::ignore, b) = std::make_tuple(1, 2, 3);
    std::printf("a=%d b=%d\n", a, b);
    std::ignore = 42;
    return 0;
}
