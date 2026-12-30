#include <type_traits>
#include <cstdio>
int main() {
    std::printf("int=%d const=%d\n", (int)std::is_same<std::type_identity<int>::type, int>::value, (int)std::is_same<std::type_identity<const int>::type, const int>::value);
    return 0;
}
