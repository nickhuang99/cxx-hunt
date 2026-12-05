template<class T> struct A {};
using L = decltype(+[]{});
using L2 = L;
template<> struct A<L2> { static constexpr int v = 1; };
static_assert(A<decltype(+[]{})>::v == 1, "alias chain");
int main(){}
