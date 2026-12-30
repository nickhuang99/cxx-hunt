// probe_valid — valid forms must stay accepted 3-way: explicit Container template
// argument + Container&& / const Container& / iterator pair / from_range
#include <stack>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; std::stack<int, std::vector<int>> s(std::move(v)); s.push(3);
  std::stack<int, std::vector<int>> t(v.begin(), v.begin() + 0);
  std::printf("%zu %d %zu\n", s.size(), s.top(), t.size()); return 0; }
