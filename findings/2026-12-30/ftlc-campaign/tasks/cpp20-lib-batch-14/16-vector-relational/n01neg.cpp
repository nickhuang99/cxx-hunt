#include <vector>
int main() {
  // element type without operator== -> vector operator== is ill-formed
  struct Ne { int v; bool operator<(const Ne& o) const { return v < o.v; } };
  std::vector<Ne> a{{1}}, b{{1}};
  bool r = (a == b);
  (void)r;
  return 0;
}
