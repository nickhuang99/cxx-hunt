template<class T> struct spam { void f(); };
template<class T> void spam<T>::f() {}
template<class T = decltype([]{})> struct A { void g(); };
template<class T> void A<T>::g() {}
int main(){ A<> a; a.g(); }
