#include <system_error>
#include <functional>
#include <cstdio>
int main() {
    std::error_condition c1(1, std::generic_category()), c2(1, std::generic_category()), c3(2, std::generic_category());
    std::hash<std::error_condition> h;
    std::printf("eq_hash=%d ne_hash=%d\n", (int)(h(c1) == h(c2)), (int)(h(c1) != h(c3)));
    return 0;
}
