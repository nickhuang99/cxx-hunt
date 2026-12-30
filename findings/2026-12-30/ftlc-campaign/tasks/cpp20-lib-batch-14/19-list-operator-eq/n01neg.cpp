#include <list>
struct Ne { int v; bool operator<(const Ne& o) const { return v < o.v; } };
int main() {
  // element without operator== -> list operator== is ill-formed
  std::list<Ne> a{{1}}, b{{1}};
  bool r = (a == b);
  (void)r;
  return 0;
}
