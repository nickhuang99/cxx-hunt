#include <vector>
struct EqOnly { int v; bool operator==(const EqOnly& o) const { return v == o.v; } };
int main() {
  // no operator< / <=> on the element -> vector operator<=> is ill-formed
  std::vector<EqOnly> a{{1}}, b{{2}};
  auto c = a <=> b;
  (void)c;
  return 0;
}
