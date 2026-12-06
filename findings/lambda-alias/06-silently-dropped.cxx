template<int N> using LN = decltype([](int x){ return x + N; });
int g(LN<1> a) { return 42; }
int main(){ return g(LN<1>{}); }
