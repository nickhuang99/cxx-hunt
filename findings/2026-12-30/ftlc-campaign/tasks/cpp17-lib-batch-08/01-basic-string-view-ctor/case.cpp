#include <string_view>
int main() {
    const char a[] = "abcdef";
    std::string_view v(a, a + 4);     // cppreference (5) template<class It, class End>: since C++20
    return static_cast<int>(v.size());
}
