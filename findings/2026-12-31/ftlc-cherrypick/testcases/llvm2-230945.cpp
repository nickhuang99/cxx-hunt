template<typename T, typename U> concept Same = __is_same(T, U);

struct X {};

template<auto V> concept C = Same<decltype(V), X>;
template<auto V> concept Fwd = C<V>;

static_assert(Fwd<X{}>);  // error: static assertion failed
