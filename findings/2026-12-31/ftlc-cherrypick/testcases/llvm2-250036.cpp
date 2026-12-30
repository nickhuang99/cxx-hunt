template <class T> concept C = sizeof(T) > 0;
template <class T> concept D = C<T> && sizeof(T) < 100;
template <template <D> class TT> struct S {};
template <C T> requires C<T> struct X {};
S<X> s;
