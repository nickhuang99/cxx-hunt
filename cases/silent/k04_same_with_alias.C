// 对照：唯一的区别是用别名 L 代替重复写 decltype 表达式
template<class T> struct A { void f(const T); };
using L = decltype(+[]{});
template<> void A<L>::f(const L){}
int main(){}
