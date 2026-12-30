#include <utility>
#include <tuple>
static_assert(std::tuple_size<std::make_index_sequence<4>>::value==4,"ts");
int main(){return 0;}
