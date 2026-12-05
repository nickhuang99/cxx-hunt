// 最小复现：主模板声明 _1_ 行，特化定义 _1_ 行，无其他。
template<class T> struct A { void f(const T); };
template<> void A<decltype(+[]{})>::f(const decltype(+[]{})){}
int main(){}
