#include <cstdio>
template<class T> struct Holder { T value; int get() { return value.x; } };
template<class T> int use(T t) { return t.x * 2; }
struct Outer {
  struct Inner { int x; };
};
int main(){
  struct Local { int x; };
  enum LocalEnum { LE1, LE2 };
  Local l{4};
  Holder<Local> h{l};
  printf("h=%d use=%d\n", h.get(), use(l));
  // unnamed type: anonymous struct as template arg
  struct { int x; } anon = {9};
  Holder<decltype(anon)> ah{anon};
  printf("anon=%d\n", ah.get());
  // anonymous enum
  Holder<decltype(LE1)> eh{ (decltype(LE1))3 };
  printf("enum=%d\n", (int)eh.value);
  // local class with member template? not required. Local type as template template arg? no.
  // local type in a lambda? test local type nested
  struct Nested { struct L2 { int x; }; L2 l2; };
  Nested n{{11}}; printf("nested=%d\n", use(n.l2));
  printf("size=%d\n", (int)sizeof(Holder<Local>));
  (void)sizeof(Holder<LocalEnum>);
  return 0;
}
