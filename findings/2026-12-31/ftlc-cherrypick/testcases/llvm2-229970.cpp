#include <cstdio>

int gv = 5;

struct W {
  int value;
  consteval W(int x) : value(x) {}
};

struct S {
  int member = [captured = W(gv).value] { return captured; }();
};

int main() {
  gv = 42;
  std::printf("%d\n", S{}.member);
}
