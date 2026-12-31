#include <functional>
#include <cstdio>
int main() {
    std::ranges::not_equal_to ne;
    std::printf("1!=2=%d 1!=1=%d\n", (int)ne(1, 2), (int)ne(1, 1));
    return 0;
}
