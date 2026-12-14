// PR c++/129335
// { dg-do compile { target c++23 } }

template<class, class>
struct is_same { static constexpr bool value = false; };
template<class T>
struct is_same<T, T> { static constexpr bool value = true; };

template<class T, int N>
struct Span {};

template<class T, int M>
struct Ref {};

template<class T, int N, class R>
struct Base {
  Base(Span<T, N>) {}
};

template<int M>
struct Outer1 {
  template<class T, int N>
  struct Io : Base<T, N, Ref<T, M>> {
    using Base<T, N, Ref<T, M>>::Base;
  };

  template<class T, int N>
  Io(Span<T, N>) -> Io<T, N>;
};

template<int M>
struct Outer2 {
  template<class T, int N>
  struct Io : Base<T, N, Ref<T, M>> {
    using Base<T, N, Ref<T, M>>::Base;
  };
};

template<int K>
struct Outer3 {
  template<int M>
  struct Middle {
    template<class T, int N>
    struct Io : Base<T, N, Ref<T, K + M>> {
      using Base<T, N, Ref<T, K + M>>::Base;
    };
  };
};

template<class T>
struct SimpleBase {
  SimpleBase(T) {}
};

template<template<class> class B>
struct Outer4 {
  template<class T>
  struct D : B<T> {
    using B<T>::B;
  };
};

template<class T, int N>
void f() {
  auto x1 = Outer1<0>::Io(Span<T, N>{});
  static_assert(is_same<decltype(x1), Outer1<0>::Io<T, N>>::value);

  auto x2 = Outer2<1>::Io(Span<T, N>{});
  static_assert(is_same<decltype(x2), Outer2<1>::Io<T, N>>::value);

  auto x3 = Outer3<1>::Middle<2>::Io(Span<T, N>{});
  static_assert(is_same<decltype(x3), Outer3<1>::Middle<2>::Io<T, N>>::value);

  auto x4 = Outer4<SimpleBase>::D(42);
  static_assert(is_same<decltype(x4), Outer4<SimpleBase>::D<int>>::value);
}

int main() {
  f<int, 4>();
}
