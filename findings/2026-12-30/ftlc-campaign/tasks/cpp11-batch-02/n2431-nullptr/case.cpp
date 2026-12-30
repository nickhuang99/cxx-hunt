// N2431 nullptr — case.cpp (-std=c++11 -O0)
#include <cstdio>
#include <cstddef>
#include <type_traits>

// overload set that nullptr disambiguates (the core motivation: no more 0/NULL ambiguity)
void f(int) { printf("f(int)\n"); }
void f(char* p) { printf("f(char*=%s)\n", p ? p : "(null)"); }

struct S { int x; int S::*pm; };

template <class T> T pick(T a, T b) { return a; }

int main() {
  f(0);
  f(nullptr);
  f((char*)0);

  // nullptr is an rvalue of type std::nullptr_t, convertible to any pointer / pointer-to-member
  std::nullptr_t np = nullptr;
  int* ip = np; (void)ip;
  void (*fp)() = np; (void)fp;
  int S::* mp = nullptr; (void)mp;

  // explicit boolean conversion is false
  printf("bool=%d size=%zu same=%d\n",
         (int)(bool)np, sizeof(std::nullptr_t),
         (int)std::is_same<std::nullptr_t, decltype(nullptr)>::value);
  printf("tmpl_type_is_nt=%d\n",
         (int)std::is_same<decltype(pick(nullptr, nullptr)), std::nullptr_t>::value);
  printf("eq=%d,%d nt=%d\n", (int)(nullptr == nullptr), (int)(nullptr == 0),
         (int)(nullptr != (void*)0));
  return 0;
}
