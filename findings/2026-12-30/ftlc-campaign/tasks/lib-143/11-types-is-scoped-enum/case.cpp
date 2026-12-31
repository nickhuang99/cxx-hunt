#include <type_traits>
#include <cstdio>
enum class E { A };
enum U { B };
int main() {
    std::printf("e=%d u=%d i=%d\n", (int)std::is_scoped_enum<E>::value, (int)std::is_scoped_enum<U>::value, (int)std::is_scoped_enum<int>::value);
    return 0;
}
