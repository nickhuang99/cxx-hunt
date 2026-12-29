#include <type_traits>
int (*p)(double) = nullptr;
static_assert(std::is_same_v<decltype(p), int(*)(double)>);
int main(){}
