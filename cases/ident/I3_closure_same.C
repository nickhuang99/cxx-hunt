template<class A, class B> struct Eq { static constexpr bool v=false; };
template<class A> struct Eq<A,A> { static constexpr bool v=true; };
static_assert(!Eq<decltype([]{}) , decltype([]{})>::v, "不同 lambda 闭包必不同");
static_assert( Eq<decltype(+[]{}), decltype(+[]{})>::v, "decay 后应相同");
int main(){}
