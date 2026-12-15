// P3822R2 compound requirement 里的条件 noexcept
template<class T> concept C = requires(T t) { { t.f() } noexcept; };
struct S { void f() noexcept; };
struct N { void f(); };
static_assert(C<S>);
static_assert(!C<N>);
int main(){}
