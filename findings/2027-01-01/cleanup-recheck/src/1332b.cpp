#include <utility>
static_assert(std::tuple_size<std::integer_sequence<size_t,0,1,2>>::value == 3);
int main(){}
