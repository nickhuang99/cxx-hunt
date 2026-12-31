#include <future>
#include <iostream>
int main() {
  const std::error_category& c = std::future_category();
  bool same = &c == &std::future_category();
  bool named = c.name() != 0 && *c.name() != 0;
  std::cout << same << " " << named << "\n";
  return (same && named) ? 0 : 1;
}
