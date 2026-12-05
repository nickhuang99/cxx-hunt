template<class T> struct A { static const T v; };
template<> const decltype(+[]{}) A<decltype(+[]{}) >::v{};
int main(){}
