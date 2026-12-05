// 判别：A<decltype(+[]{})> 与 A<void(*)()> 是否同一特化？
template<class T> struct A { int v = 0; };
template<> struct A<void(*)()> { int v = 1; };          // 显式特化，规范化类型
template<class T,class U> struct Same { static constexpr bool v=false; };
template<class T> struct Same<T,T> { static constexpr bool v=true; };
// 关键断言：经由 decltype(+lambda) 的写法是否命中上面那个显式特化
static_assert(A<decltype(+[]{})>{}.v == 1, "decltype(+lambda) 应命中 A<void(*)()> 特化");
static_assert(Same<decltype(+[]{}), void(*)()>::v, "两者应同型");
int main(){}
