#include <cstdio>
#include <type_traits>
template<class... Ts> struct count { static const int value = sizeof...(Ts); };
template<typename... Args> int sum(Args... args) { int t = 0; int arr[] = {0, (t += args, 0)...}; (void)arr; return t; }
template<class T> T maxof(T a) { return a; }
template<class T, class... R> T maxof(T a, R... r) { T m = maxof(r...); return a > m ? a : m; }
template<class...> struct Tuple {};
template<class T, class... R> struct Tuple<T, R...> { T head; Tuple<R...> tail; };
template<template<class...> class C, class... Ts> int cnt(C<Ts...>*) { return sizeof...(Ts); }
void print() {}
template<class T, class... R> void print(T v, R... r) { printf("%d ", v); print(r...); }
int main(){
  printf("count=%d %d\n", count<>::value, count<int,char,double>::value);
  printf("sum=%d\n", sum(1,2,3,4));
  printf("max=%d\n", maxof(3,9,2,7));
  Tuple<int,char> t{5, Tuple<char>{'x', Tuple<>{}}};
  printf("tuple=%d %c\n", t.head, t.tail.head);
  printf("cnt=%d\n", cnt((Tuple<int,int,char>*)0));
  print(7,8,9); printf("\n");
  printf("empty=%d\n", (int)std::is_same<count<>, count<>>::value);
  return 0;
}
