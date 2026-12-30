#include <ranges>
struct MutOnly {
  int d[2] = {1, 2};
  int* begin() { return d; }
  int* end() { return d + 2; }
};
int main() {
  MutOnly m;
  auto it = std::ranges::crbegin(m);
  (void)it;
  return 0;
}
