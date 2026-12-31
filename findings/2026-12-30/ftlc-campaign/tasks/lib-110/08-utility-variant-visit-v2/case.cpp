#include <variant>
#include <cstdio>
struct V { int operator()(int x) const { return x; } int operator()(double x) const { return (int)x; } };
int main(){ std::variant<int, double> v(2.5);
  printf("%d\n", std::visit(V{}, v)); }
