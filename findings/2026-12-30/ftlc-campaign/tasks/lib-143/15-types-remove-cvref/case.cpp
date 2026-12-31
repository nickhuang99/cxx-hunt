#include <type_traits>
#include <cstdio>
int main() {
    std::printf("cr=%d v=%d r=%d\n",
        (int)std::is_same_v<std::remove_cvref_t<const int&>, int>,
        (int)std::is_same_v<std::remove_cvref_t<volatile int>, int>,
        (int)std::is_same_v<std::remove_cvref_t<int&&>, int>);
    return 0;
}
