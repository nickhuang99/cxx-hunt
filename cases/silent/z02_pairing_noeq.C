// 对照：把实参类型换成显式等价类型 void(*)(),
// 若 gcc 接受，则问题不在"语义不同"，而在"从 decltype(lambda) 推导回 void(*)() 的配对"。
template<class T> struct A { void foo(const T); };
typedef void (*Fn)();
template<> void A<Fn>::foo(const Fn){}
template<class T> void A<T>::foo(const T){}
int main(){ return 0; }
