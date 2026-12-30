// probe_move — the Container&& overload is also too permissive: a std::vector<int>
// rvalue is not a std::deque<int> (the default Container), so this is ill-formed too.
// gcc/clang reject, ftlc accepts (it just appends the range).
#include <stack>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; std::stack<int> s(std::move(v));
  std::printf("%zu %d\n", s.size(), s.top()); return 0; }
