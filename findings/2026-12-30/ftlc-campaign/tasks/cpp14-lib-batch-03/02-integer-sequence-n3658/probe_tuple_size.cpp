// probe: std::tuple_size<std::integer_sequence<...>> is a C++26 [intseq.binding] specialization
// (P2590R2), must not exist in -std=c++14
#include <tuple>
#include <utility>
static_assert(std::tuple_size<std::make_index_sequence<3>>::value == 3, "C++26 specialization");
int main() { return 0; }
