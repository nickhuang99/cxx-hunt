#include <type_traits>
int f(double){ return 1; }
auto (*p)(double) -> int = &f;
static_assert(std::is_same_v<decltype(p), int(*)(double)>);
int main(){}
