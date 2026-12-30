#include <variant>
#include <cstdio>
struct V { int operator()(int& x) const { return 1; } int operator()(int&& x) const { return 2; } };
int main(){ std::variant<int> v(5);
  printf("%d %d\n", std::visit(V{}, v), std::visit(V{}, std::move(v))); }
