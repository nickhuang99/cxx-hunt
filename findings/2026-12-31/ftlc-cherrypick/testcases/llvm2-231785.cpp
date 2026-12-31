#include <cstdio>
#include <type_traits>
template <class T> struct A {};
void g() { std::printf("g called\n"); }

template <class S> int depth(S) { return 0; }
template <class R, class Q> int depth(R (*)(Q)) { return 1 + depth(Q()); }

template <class R, class P1, class P2> void h(R (*f)(P1, P2)) {
  std::printf("null=%d\n", f == nullptr ? 1 : 0);
  std::printf("P1 is int(*)(int(*)(int)): %d\n",
              (int)std::is_same<P1, int (*)(int (*)(int))>::value);
  std::printf("P1 depth: %d\n", depth(P1()));
  std::printf("sizeof(P1)==sizeof(f): %d\n", (int)(sizeof(P1) == sizeof(f)));
}

void b() {
  h((int(*)(int(int(x([[maybe_unused]] int))), A<struct x *>()))(g(), nullptr));
}
int main() { b(); }
