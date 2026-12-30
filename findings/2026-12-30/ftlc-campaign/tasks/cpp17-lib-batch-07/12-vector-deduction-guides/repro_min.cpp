#include <vector>
#include <type_traits>
int main() {
    std::vector v{1, 2.0};                     // gcc/clang: std::vector<double>{1.0, 2.0}
    static_assert(std::is_same_v<decltype(v), std::vector<double>>);
    return v.size() == 2 ? 0 : 1;
}
