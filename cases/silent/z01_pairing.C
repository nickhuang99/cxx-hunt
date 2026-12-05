// 核心问题：特化成员的 out-of-line 定义，能否与通用模板的隐式声明配对？
// 标准：必须配对（T 被推导为 void(*)()）。clang 接受；gcc 报 ambiguating。
template<class T> struct A { void foo(const T); };
template<> void A<decltype(+[]{})>::foo(const decltype(+[]{})){}
template<class T> void A<T>::foo(const T){}
int main(){ return 0; }
