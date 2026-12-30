template<auto V> concept Arg = true;
template<auto... Args> concept C = (... && Arg<Args>);
static_assert(C<2>);
