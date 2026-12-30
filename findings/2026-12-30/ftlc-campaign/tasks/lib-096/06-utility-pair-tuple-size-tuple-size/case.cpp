#include <utility>
#include <cstdio>
int main() {
    std::printf("ts=%d rhs=%d\n", (int)std::tuple_size<std::pair<int, double>>::value, (int)std::tuple_size<std::pair<char, char>>::value);
    return 0;
}
