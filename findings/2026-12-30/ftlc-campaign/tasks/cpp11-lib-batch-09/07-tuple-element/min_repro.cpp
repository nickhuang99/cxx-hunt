// min repro: tuple_element index out of range for std::array must be ill-formed
#include <array>
#include <tuple>
#include <type_traits>
int main() {
    typedef std::tuple_element<3, std::array<int,2>>::type T;   // out of range
    return std::is_same<T, int>::value ? 0 : 1;
}
