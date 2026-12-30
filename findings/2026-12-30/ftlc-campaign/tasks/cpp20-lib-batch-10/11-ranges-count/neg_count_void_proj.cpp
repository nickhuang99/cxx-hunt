#include <algorithm>
#include <vector>
struct V{void f() const{}};
int main(){std::vector<V> v(1);
  return (int)std::ranges::count(v, 1, [](const V&x){ return x.f(); });}
