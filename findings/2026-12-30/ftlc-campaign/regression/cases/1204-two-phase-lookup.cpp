#include <cstdio>
struct A {};
template<class T> void f(T) { std::puts("#1"); }
template<class T> void g(T* t) { (f)(t); }
template<class T> void f(T*) { std::puts("#2"); }
int main(){ A* p = nullptr; g(p); }
