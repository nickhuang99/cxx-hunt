// lambda 出现在非类型模板实参的类型里
template<auto L = []{}> struct B { static constexpr int v = 1; };
static_assert(B<>::v == 1);
int main(){}
