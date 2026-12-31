template<auto> struct C {};
template <typename T, typename U, U T::* V>
void zoink(C<V>) { }

struct S { int _m; };

void go() { zoink(C<&S::_m>{}); }
