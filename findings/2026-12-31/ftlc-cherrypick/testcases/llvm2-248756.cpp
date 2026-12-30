template<typename ...T> struct D {
  template<typename... U> using B = int(int (*...p)(T, U));
  template<typename U1, typename U2> D(B<U1, U2>*);
};
using foo = D<float>::B<int>;
