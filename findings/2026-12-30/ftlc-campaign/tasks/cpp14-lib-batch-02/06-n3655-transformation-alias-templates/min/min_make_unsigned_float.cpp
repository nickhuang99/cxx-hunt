#include <type_traits>
#include <cstdio>
// make_unsigned requires an integral/enumeration type (not bool, not float).
int main() {
    std::printf("%zu\n", sizeof(std::make_unsigned_t<float>));   // ill-formed
    return 0;
}
