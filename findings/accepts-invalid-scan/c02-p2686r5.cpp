// P2686R5 constexpr structured bindings ; clang official: No (cppref 22 partial)
struct S{int a; int b;};
constexpr auto f(){ S s{1,2}; auto [x,y]=s; return x+y; }
static_assert(f()==3);
int main(){}
