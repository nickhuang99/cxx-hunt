#include <type_traits>
#include <cstdio>
int main() {
    std::printf("a=%d b=%d\n", (int)std::negation<std::true_type>::value, (int)std::negation<std::false_type>::value);
    return 0;
}
