// a constexpr lambda calling a non-constexpr function must fail in constant expr
int g(int x) { return x; }
constexpr auto f = [](int x) constexpr { return g(x); };
static_assert(f(1) == 1, "must fail");
int main(){ return 0; }
