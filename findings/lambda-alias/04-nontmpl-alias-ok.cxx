using L = decltype([](int x){ return x; });
template<class T> void f(T) {}
template<> void f<L>(L) {}
int main(){ f(L{}); }
