#include <type_traits>
static_assert(std::is_bounded_array_v<int(&)[3]>);  // reference is not array -> must be false
int main(){}
