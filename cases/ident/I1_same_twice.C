// 同一 decltype(lambda) 出现两次，是否同一类型？
template<class T> struct Same { static constexpr bool v = false; };
template<> struct Same<int> { static constexpr bool v = true; };
template<class A, class B> struct Same2 { static constexpr bool v = false; };
template<class A> struct Same2<A,A> { static constexpr bool v = true; };
static_assert(Same2<decltype(+[]{}), decltype(+[]{})>::v, "two decltype(+lambda) should be same type");
int main(){}
