#include <vector>
#include <type_traits>
int main() {
    std::vector v{2.0, 1};                     // gcc/clang: ill-formed (narrowing to value_type int)
    static_assert(std::is_same_v<decltype(v), std::vector<int>>);
    return 0;
}
