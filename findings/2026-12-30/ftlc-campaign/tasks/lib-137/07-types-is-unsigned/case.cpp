#include <type_traits>
#include <cstdio>
enum class E : unsigned char { A };
int main() {
    std::printf("u=%d i=%d b=%d e=%d\n",
        (int)std::is_unsigned_v<unsigned int>,
        (int)std::is_unsigned_v<int>,
        (int)std::is_unsigned_v<bool>,
        (int)std::is_unsigned_v<E>);
    return 0;
}
