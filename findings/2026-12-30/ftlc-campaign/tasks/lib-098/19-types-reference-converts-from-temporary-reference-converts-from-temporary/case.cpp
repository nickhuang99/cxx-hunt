#include <type_traits>
#include <cstdio>
int main() {
    std::printf("dangling=%d ok=%d\n", (int)std::reference_converts_from_temporary<const int&, int>::value, (int)std::reference_converts_from_temporary<const int&, const int&>::value);
    return 0;
}
