#include <type_traits>
#include <cstdio>
int main() {
    std::printf("rcv=%d same=%d\n", (int)std::is_same<std::remove_cvref<const int&>::type, int>::value, (int)std::is_same<std::remove_cvref<int>::type, int>::value);
    return 0;
}
