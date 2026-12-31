template<typename...> struct S;
template<typename T, int N> struct R : R<typename R<T, N-1>::type, 2> {};
template<typename ...T> struct R<S<T...>, 1> { typedef S<T..., T...> type; };

using Foo = R<S<int>, 2>::type;
