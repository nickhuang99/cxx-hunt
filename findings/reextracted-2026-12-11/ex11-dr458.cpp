template<class T> struct A {
  typedef void C;
  template<class U> void g(U);
};
template<class B> template<class C> void A<B>::g(C) {
  C c;   // 应指成员模板的参数C，不是A的typedef C
}
int main(){ A<int> a; a.g(0); }
