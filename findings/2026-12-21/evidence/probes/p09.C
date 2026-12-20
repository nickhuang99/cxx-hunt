// requires-expression with local parameter and unevaluated lambda
template<class T> constexpr bool ok = requires { typename T::type; };
struct A { using type=int; };
static_assert(ok<A>);
int main(){}
