// tzdb_list (C++20, P0355R7) — 穿透性用例: 单例、front、迭代、erase_after
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  tzdb_list& l = get_tzdb_list();
  const tzdb& f = l.front();
  printf("front_matches_get=%d ver_nonempty=%d\n", (&f == &get_tzdb()) ? 1:0, f.version.empty()?0:1);
  printf("begin_is_front=%d cend_ge_begin=%d\n", (&*l.begin() == &f) ? 1:0, (l.cbegin() != l.cend()) ? 1:0);
  // erase_after(begin()) 合法但可能删掉刚 reload 出的项；只在 size>1 时演示
  auto n = 0; for (auto it = l.begin(); it != l.end(); ++it) ++n;
  printf("count_ge1=%d\n", n >= 1 ? 1:0);
  return 0;
}
