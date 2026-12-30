// cpp23-lib-batch-18 / operator==,<=>(std::flat_map)  [P0429R9 <flat_map>]
#include <flat_map>
#include <compare>
#include <cstdio>
int main() {
  std::flat_map<int, char> a{{1,'a'},{2,'b'},{3,'c'}};
  std::flat_map<int, char> b{{1,'a'},{2,'b'},{3,'c'}};
  std::flat_map<int, char> c{{1,'a'},{2,'z'},{3,'c'}};
  std::flat_map<int, char> d{{1,'a'},{2,'b'}};
  std::flat_map<int, char> e{{1,'b'},{2,'b'},{3,'c'}};
  std::printf("eq=%d ne=%d szdiff_eq=%d\n", (int)(a==b), (int)(a!=c), (int)(a==d));
  auto r1 = (a <=> b); auto r2 = (a <=> c); auto r3 = (a <=> d); auto r4 = (a <=> e);
  std::printf("r1eq=%d r2ne=%d lt_ab=%d gt_ad=%d lt_ae=%d\n",
    (int)(r1==std::strong_ordering::equal), (int)(r2!=std::strong_ordering::equal),
    (int)(a<b), (int)(a>d), (int)(a<e));
  std::printf("r3gt=%d r4lt=%d\n", (int)(r3>0), (int)(r4<0));
}
