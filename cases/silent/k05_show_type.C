// 用不完整类型强制打印 gcc 眼中的参数类型
template<class T> struct Show;                 // 故意不完整
template<class T> struct A { void f(const T); };
template<> void A<decltype(+[]{})>::f(const decltype(+[]{})){}
// 触发诊断，让它把真实推导出的类型打印出来
Show<decltype(+[]{})> *diag1;
int main(){}
