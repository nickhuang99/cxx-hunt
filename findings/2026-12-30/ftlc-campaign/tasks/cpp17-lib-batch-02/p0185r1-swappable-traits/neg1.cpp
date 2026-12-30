#include <type_traits>
static_assert(std::is_swappable<void>::value, "void is not swappable");
int main(){}
