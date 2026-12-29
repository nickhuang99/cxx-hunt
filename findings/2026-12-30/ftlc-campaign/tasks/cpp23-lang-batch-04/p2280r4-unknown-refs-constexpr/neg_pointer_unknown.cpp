// Negative probe: pointers to unknown objects are still rejected in constant expressions
// (P2280R4 only relaxed references; actual pointer values are not constant)
#include <cstddef>
template <typename T, std::size_t N>
constexpr std::size_t array_size_ptr(T (*)[N]) { return N; }
void check_ptr(int const (*param)[3]) {
    constexpr auto s = array_size_ptr(param);   // error: 'param' is not a constant expression
}
int main() { return 0; }
