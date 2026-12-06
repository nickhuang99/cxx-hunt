#include <type_traits>
template<int N> using LN = decltype([](int x){ return x + N; });
static_assert(std::is_same_v<LN<1>, LN<1>>, "alias-template specializations differ");
int main(){}
