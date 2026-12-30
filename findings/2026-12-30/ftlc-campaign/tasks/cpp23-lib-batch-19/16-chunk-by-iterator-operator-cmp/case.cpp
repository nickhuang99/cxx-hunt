// cpp23-lib-batch-19 / operator== (chunk_by_view::iterator)
// page: ranges/chunk by view/iterator/operator cmp | C++23 | paper: P2443R1
#include <ranges>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,10,11,20,30};
  auto cb = v | std::views::chunk_by([](int a, int b){ return b == a + 1; });
  auto i = cb.begin(); auto j = i; ++j;
  std::printf("eq=%d ne=%d\n", (int)(i==j), (int)(i!=j));
  auto c = cb.begin(); ++c; ++c; ++c;
  std::printf("sent_eq=%d last=%d\n", (int)(c == std::default_sentinel), *(*i).begin());
  int n=0; for (auto it = cb.begin(); it != std::default_sentinel; ++it) ++n;
  std::printf("n=%d end_sent=%d\n", n, (int)(cb.end()==std::default_sentinel));
  return 0;
}
