template<int N> using LN = decltype([](int x){ return x + N; });
int g(LN<1>) { return 1; }
int g(LN<1>) { return 2; }
