#include <type_traits>
#include <cstdio>
int main() {
    std::printf("ii=%d ic=%d const=%d\n",
        (int)std::is_same_v<int, int>,
        (int)std::is_same_v<int, const int>,
        (int)std::is_same_v<int&, const int&>);
    return 0;
}
