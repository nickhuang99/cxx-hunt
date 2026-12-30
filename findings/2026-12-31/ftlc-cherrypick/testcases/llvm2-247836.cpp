struct B {};
struct X {
  template<int> static void f(int);
  template<int, class U> static void f(U&);
};
template<class T> decltype(X::f<1>(T())) h(int);
template<class T> void h(...);
void g() { h<B>(0); }
