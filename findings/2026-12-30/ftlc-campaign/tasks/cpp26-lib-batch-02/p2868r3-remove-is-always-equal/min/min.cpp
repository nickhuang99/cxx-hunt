#include <memory>
template<class A> concept has_iae = requires { typename A::is_always_equal; };
static_assert(!has_iae<std::allocator<int>>);
int main(){}
