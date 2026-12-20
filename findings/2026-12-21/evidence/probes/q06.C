// constexpr lambda with mutable in constant expression (C++17 ok)
constexpr auto f = []{ int x=0; return x; }();
static_assert(f==0);
int main(){}
