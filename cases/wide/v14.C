template<class T> struct A { void foo(const T); };
template<> void A<decltype(+[]{}) >::foo(const decltype(+[]{})){}
int main(){ A<decltype(+[]{})> a; a.foo(nullptr); }
