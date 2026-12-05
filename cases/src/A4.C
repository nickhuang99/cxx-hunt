template<class T> struct A {
  template<class U = decltype([]{})> void f();
};
template<class T> template<class U> void A<T>::f() {}
int main(){ A<int> a; a.f(); }
