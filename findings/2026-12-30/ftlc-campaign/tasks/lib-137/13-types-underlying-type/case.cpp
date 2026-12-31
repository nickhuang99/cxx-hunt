#include <type_traits>
#include <cstdio>
enum class E : short { A = 1 };
enum F : unsigned char { B = 2 };
int main() {
    std::printf("E_short=%d F_uchar=%d size=%d\n",
        (int)std::is_same_v<std::underlying_type_t<E>, short>,
        (int)std::is_same_v<std::underlying_type_t<F>, unsigned char>,
        (int)sizeof(std::underlying_type_t<E>));
    return 0;
}
