template<class... T> constexpr auto f(T... t){ return t...[0]; }
static_assert(f(7,8)==7);
int main(){}
