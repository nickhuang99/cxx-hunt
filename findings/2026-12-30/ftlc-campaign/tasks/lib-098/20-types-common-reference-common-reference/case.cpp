#include <type_traits>
#include <cstdio>
int main() {
    std::printf("same=%d\n", (int)std::is_same<std::common_reference<int&, int&>::type, int&>::value);
    return 0;
}
