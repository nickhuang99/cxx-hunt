#include <array>
struct NoCmp { int v; };
int main() {
  // element type with no comparison at all -> array operator== is ill-formed
  std::array<NoCmp, 1> a{{{1}}}, b{{{2}}};
  bool r = (a == b);
  (void)r;
  return 0;
}
