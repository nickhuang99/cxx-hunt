template<class T, class... U> concept OneOf = (__is_same(T, U) || ...);
template<class P> concept Part = OneOf<P, short> || __is_same(P, int);
template<Part... Ps> int f(Ps...) { return 0; }
int x = f(1, short(2));
