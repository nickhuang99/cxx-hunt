template <int I> requires (I == 1) constexpr int one_v = 1;
template <int I> void f(int (*)[one_v<I>]) {}
int main() { f<1>(nullptr); return 0; }
