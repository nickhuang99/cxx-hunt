template<int N> using LN = decltype([](int x){ return x + N; });
void probe() {
  LN<1> a;
  LN<1> b;
}
