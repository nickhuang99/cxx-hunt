template<int N> using LN = decltype([](int x){ return x + N; });
template<class T> void f(T) {}
template<> void f<LN<1>>(LN<1>) {}
int main(){ f(LN<1>{}); }
