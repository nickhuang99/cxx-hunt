// P3822R2: { expr } noexcept(condition) -> type-constraint;
template<class T, bool noexc> concept C = requires(T t) { { t.f() } noexcept(noexc) -> void; };
struct S { void f() noexcept; };
static_assert(C<S, true>);
int main(){}
