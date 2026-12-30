// N2258 Template aliases — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <type_traits>

template <class T> struct Box { T v; };

// alias template (C++03 had no way to name a partially-specialised template)
template <class T> using BoxOfT = Box<T>;
template <class T> using BoxPtr = Box<T>*;

// alias template whose RHS is another alias template
template <class T> using BoxBox = BoxOfT<BoxOfT<T>>;

// alias template as template-template argument
template <template <class> class TT, class T> struct Wrap { typedef TT<T> type; };

// alias template inside a class template (dependent scope) + nested alias
template <class T> struct Outer {
  using Inner = Box<T>;
  template <class U> using Rebox = Box<Inner>;
};

// classic N2258 motivation: make std::allocator rebinding readable
template <class T> struct MyAlloc { typedef T value_type; };
template <class T> using AllocOf = MyAlloc<T>;
template <class T> using VecAlloc = AllocOf<T>;

int main() {
  BoxOfT<int> b; b.v = 42;
  BoxBox<int> bb; bb.v.v = 7;
  Wrap<Box, int>::type w; w.v = 3;
  Outer<int>::Inner oi; oi.v = 5;
  Outer<int>::Rebox<char> rb; rb.v.v = 9;
  BoxPtr<int> p = &b;
  VecAlloc<short> va; (void)va;
  int same = std::is_same<BoxOfT<int>, Box<int> >::value;
  int same2 = std::is_same<BoxBox<int>, Box<Box<int> > >::value;
  int same3 = std::is_same<Wrap<Box, int>::type, Box<int> >::value;
  printf("%d %d %d %d %d %d\n", b.v, bb.v.v, w.v, oi.v, rb.v.v, p->v);
  printf("same=%d,%d,%d\n", same, same2, same3);
  return 0;
}
