#include <type_traits>
auto (*p)(double) -> int = nullptr;
static_assert(std::is_same_v<decltype(p), int(*)(double)>);
int main(){}
