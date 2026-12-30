#include <mdspan>
#include <type_traits>
static_assert(std::is_same_v<std::dims<2>, std::dextents<std::size_t, 2>>);
int main() {}
