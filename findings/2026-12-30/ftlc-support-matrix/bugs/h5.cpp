#include <type_traits>
auto (*p)(double) -> int = 0;
static_assert(std::is_same_v<decltype(p), int(*)(double)>);
int main(){}
