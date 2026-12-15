// P3822R2 conditional noexcept specifiers in compound requirements: 带条件的 noexcept 形式
template<class T> concept C = requires(T t) { { t.f() } noexcept(true); };
struct S { void f() noexcept; };
static_assert(C<S>);
int main(){}
