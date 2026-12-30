// Minimal repro: std::shift_left on const elements accepted by ftlc (Cpp17MoveAssignable precondition)
#include <algorithm>
#include <vector>
int main() {
  const std::vector<int> v{1, 2, 3};
  auto e = std::shift_left(v.begin(), v.end(), 1);
  return (int)(e - v.begin());
}
