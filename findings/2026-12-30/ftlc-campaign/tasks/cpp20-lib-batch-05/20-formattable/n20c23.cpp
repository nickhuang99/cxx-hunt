// companion probe at -std=c++23
#include <format>
#include <vector>
#include <cstdio>
struct NoFmt { int v; };
int main() {
  printf("%d %d %d %d\n", (int)std::formattable<int, char>,
         (int)std::formattable<std::vector<int>, char>,
         (int)std::formattable<NoFmt, char>,
         (int)std::formattable<const int&, char>);
  return 0;
}
