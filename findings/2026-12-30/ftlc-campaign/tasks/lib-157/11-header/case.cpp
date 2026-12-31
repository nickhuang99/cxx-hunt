#include <type_traits>
#include <cstdio>
int main() {
    printf("%d%d%d%d\n", (int)std::is_same<int, int>::value, (int)std::is_integral<int>::value,
           (int)std::is_integral<double>::value, (int)std::is_unsigned<unsigned>::value);
    return 0;
}
