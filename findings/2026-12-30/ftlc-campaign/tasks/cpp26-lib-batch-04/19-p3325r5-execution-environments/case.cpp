// P3325R5 A utility for creating execution environments (C++26)
#include <execution>
int main() {
  auto e = std::execution::env{std::execution::prop{std::execution::get_allocator, 1}};
  auto v = std::execution::query(e, std::execution::get_allocator);
  (void)v;
}
