#include <type_traits>
#include <cstdio>
int main() {
    std::printf("%d\n", (int)std::is_same<std::make_signed_t<bool>, int>::value);  // make_signed<bool> ill-formed
    return 0;
}
