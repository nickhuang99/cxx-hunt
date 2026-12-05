// 对照：去掉通用模板的 out-of-line 定义（只保留特化）
// 若通过，则冲突确系"特化定义 vs 通用定义"的配对。
template<class T> struct A { void foo(const T); };
template<> void A<decltype(+[]{})>::foo(const decltype(+[]{})){}
int main(){ return 0; }
