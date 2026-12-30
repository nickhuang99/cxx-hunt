// probe_queue — same root cause as repro_min (stack), different adaptor
// adaptors.hpp:95-96 declares the SAME unconstrained C2 template constructor on std::queue:
//   template <class C2> requires requires(const C2& x) { x.begin(); x.end(); }
//   explicit queue(const C2& x) : c(x.begin(), x.end()) {}
// gcc/clang reject, ftlc accepts.
#include <queue>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; std::queue<int> q(v);
  std::printf("%zu %d\n", q.size(), q.front()); return 0; }
