// N4051: typename in a template template parameter (C++17)
// [temp.param] / cppreference: language/template_parameters.html
//   template<template<typename> typename C> ...
#include <cstdio>
template<class T> struct Box { T v; Box(){} explicit Box(T x):v(x){} };
template<template<typename> class C> struct Wrap { C<int> c; };
template<template<typename> typename C> struct Wrap2 { C<int> c; };
template<template<typename T> class C, template<typename U> typename D> struct Both { C<int> a; D<long> b; };
int main(){
  Wrap<Box> w; w.c = Box<int>(3);
  Wrap2<Box> w2; w2.c = Box<int>(4);
  Both<Box,Box> b; b.a = Box<int>(5); b.b = Box<long>(6);
  std::printf("%d %d %d %ld\n", w.c.v, w2.c.v, b.a.v, b.b.v);
  return 0;
}
