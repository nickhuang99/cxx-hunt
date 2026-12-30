// identifier with special meaning: import — still a valid identifier in C++20 outside module syntax
#include <cstdio>
struct Config { int import; };
int import = 4;
int use(int import) { return import * 2; }
namespace ns { inline int import = 1; }
int main() {
  Config c{5};
  int local_import = 6;
  std::printf("%d %d %d %d %d\n", import, c.import, use(3), ns::import, local_import);
  if (false) { import = 0; }
  return (import == 4 && c.import == 5 && use(3) == 6 && ns::import == 1 && local_import == 6) ? 0 : 1;
}
