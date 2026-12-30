#include <set>
int main() {
  // no std::erase for associative containers
  std::multiset<int> m{1, 1, 2};
  std::erase(m, 1);
  return 0;
}
