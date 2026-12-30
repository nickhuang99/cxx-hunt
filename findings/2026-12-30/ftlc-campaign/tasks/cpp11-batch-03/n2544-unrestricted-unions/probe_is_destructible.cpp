#include <string>
#include <type_traits>
union U { int i; std::string s; };
union V { int i; std::string s; V() : i(1) {} };
static_assert(std::is_destructible<U>::value, "U");
static_assert(!std::is_destructible<V>::value, "V");
int main(){ return 0; }
