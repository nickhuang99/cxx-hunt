// N1791: Extended friend declarations (C++11)
// Why: in C++98 you could not name a type as friend without the elaborated
// `class`/`struct` keyword or without a prior declaration; C++11 [class.friend]
// allows a simple-type-specifier and template parameters to be named as friend.
#include <cstdio>
template<class T> class X;          // never defined: X<int> cannot be instantiated
class A {
  int secret;  // private
public:
  A(int s) : secret(s) {}
  template<class T> friend class X;  // template parameter as friend
  friend class B;                     // simple-type-specifier without elaborated type
};
class B {
public:
  static int peek(const A& a){ return a.secret; }
};
template<class T> class X {
public:
  static int touch(const A& a){ return a.secret; }
};
int main(){
  A a(41);
  std::printf("%d %d\n", B::peek(a), X<int>::touch(a));
  return 0;
}
