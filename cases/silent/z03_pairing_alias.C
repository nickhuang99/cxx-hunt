// 对照：用 using 别名代替重复写 decltype 表达式
template<class T> struct A { void foo(const T); };
using L = decltype(+[]{});
template<> void A<L>::foo(const L){}
template<class T> void A<T>::foo(const T){}
int main(){ return 0; }
