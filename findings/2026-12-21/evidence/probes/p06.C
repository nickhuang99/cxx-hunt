// structured binding in constexpr with tuple-like
#include <tuple>
constexpr auto t = std::tuple{1,2};
constexpr auto [a,b] = t;
static_assert(a==1 && b==2);
int main(){}
