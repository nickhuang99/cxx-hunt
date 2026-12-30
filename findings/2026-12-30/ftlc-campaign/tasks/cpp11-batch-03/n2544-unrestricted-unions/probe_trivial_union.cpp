#include <type_traits>
union V { int i; double d; };
static_assert(std::is_destructible<V>::value, "t");
int main(){ return 0; }
