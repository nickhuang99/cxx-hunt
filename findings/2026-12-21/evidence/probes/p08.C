// decltype(auto) lambda return with reference
int g = 5;
decltype(auto) r(){ return (g); }
static_assert(std::is_same_v<decltype(r()), int&>);
#include <type_traits>
int main(){}
