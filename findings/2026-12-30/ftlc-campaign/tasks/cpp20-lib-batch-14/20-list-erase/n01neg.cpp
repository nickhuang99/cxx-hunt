#include <list>
int main() {
  // erase_if predicate must be callable with exactly one argument
  std::list<int> l{1, 2, 3};
  auto n = std::erase_if(l, [](int x, int y) { return x < y; });
  (void)n;
  return 0;
}
