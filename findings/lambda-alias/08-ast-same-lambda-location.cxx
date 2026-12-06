template<int N> using LN = decltype([](int x){ return x + N; });
LN<1> a;
LN<1> b;
