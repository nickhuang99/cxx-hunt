template<class T = decltype(+[]{}), class U = decltype(+[]{})> struct X {
  static constexpr bool v = Same2<X<T,U>>::v;
};
int main(){}
