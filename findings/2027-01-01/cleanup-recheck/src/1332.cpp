#include <utility>
#include <tuple>
static_assert(std::tuple_size<std::make_index_sequence<3>>::value == 3);
int main() { return 0; }
