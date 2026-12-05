// 对照：不用 lambda，直接用模板参数（确认是 lambda 相关而非 out-of-line 通病）
template<class T> struct A { void foo(const T); };
template<> void A<int>::foo(const int){}
template<class T> void A<T>::foo(const T){}
int main(){ return 0; }
