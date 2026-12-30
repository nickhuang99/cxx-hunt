#include <utility>
#include <type_traits>
#include <cstdio>
int main() {
    int x = 1;
    std::printf("null=%d lvalue=%d\n", (int)std::is_within_lifetime(nullptr), (int)std::is_within_lifetime(&x));
    return 0;
}
