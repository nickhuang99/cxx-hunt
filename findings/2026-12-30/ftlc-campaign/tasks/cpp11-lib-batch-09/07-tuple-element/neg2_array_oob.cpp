// neg2: tuple_element index out of range for std::array<int,2> must be ill-formed (libstdc++ static_assert "array index is in range")
#include <array>
#include <tuple>
int main() { typedef std::tuple_element<3, std::array<int,2>>::type T; (void)sizeof(T); return 0; }
