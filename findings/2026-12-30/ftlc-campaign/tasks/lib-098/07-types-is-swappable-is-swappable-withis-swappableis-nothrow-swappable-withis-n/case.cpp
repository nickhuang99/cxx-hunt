#include <type_traits>
#include <cstdio>
int main() {
    std::printf("sw_int=%d sw_with=%d nth=%d\n", (int)std::is_swappable<int>::value, (int)std::is_swappable_with<int&, int&>::value, (int)std::is_nothrow_swappable<int>::value);
    return 0;
}
