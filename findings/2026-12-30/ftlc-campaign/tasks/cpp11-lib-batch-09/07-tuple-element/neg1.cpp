// neg1: tuple_element out of range must be ill-formed (no ::type)
#include <tuple>
#include <type_traits>
int main() { typedef std::tuple_element<5, std::tuple<int>>::type T; (void)sizeof(T); return 0; }
