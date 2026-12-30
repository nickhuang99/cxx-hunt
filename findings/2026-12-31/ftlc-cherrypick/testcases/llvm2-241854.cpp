template <class T> struct A {};
template <class T> struct B : A<T> {
  template <class T> struct S;
  template <> struct S<int> {
    virtual void foo();
  };
  void bar() { S<int> s; }
};

template struct B<int>;
