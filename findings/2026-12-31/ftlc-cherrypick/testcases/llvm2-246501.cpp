template<auto... Vs>
concept Two = sizeof...(Vs) == 2;

template<auto... Vs>
  requires Two<Vs...>
struct S {};

template<auto... Vs>
  requires Two<Vs...>
void f() {}

static_assert(!Two<1>);  // passes

S<1> s;                  // accepted, should be rejected
void g() { f<1>(); }     // accepted, should be rejected
