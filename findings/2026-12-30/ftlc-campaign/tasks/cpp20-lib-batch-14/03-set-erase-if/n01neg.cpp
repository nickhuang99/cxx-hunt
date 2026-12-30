#include <set>
int main() {
  // there is NO std::erase(set&, value) for associative containers (only erase_if);
  // [associative.reqmts] provides erasure only for the sequence containers
  std::set<int> s{1, 2};
  std::erase(s, 2);
  return 0;
}
