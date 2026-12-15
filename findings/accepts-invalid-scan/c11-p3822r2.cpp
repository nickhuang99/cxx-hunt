// P3822R2 conditional noexcept specifiers in compound requirements
template<class T> concept C = requires(T t) { { t.f() } noexcept; };
struct S { void f() noexcept; };
static_assert(C<S>);
int main(){}
