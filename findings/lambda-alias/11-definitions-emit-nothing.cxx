template<int N> using LN = decltype([](int x){ return x + N; });
void f(LN<1>) {}
void g(LN<1>) {}
