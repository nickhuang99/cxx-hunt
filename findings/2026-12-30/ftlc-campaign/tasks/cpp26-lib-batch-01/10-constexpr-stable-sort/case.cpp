#include <algorithm>
#include <array>
#include <string>
#include <cstdio>
struct P { int k; char v; };
int main(){
  constexpr auto n = []() constexpr {
    std::array<P, 5> a{{{1,'a'},{0,'b'},{1,'c'},{0,'d'},{1,'e'}}};
    std::stable_sort(a.begin(), a.end(), [](const P& x, const P& y){ return x.k < y.k; });
    return (int)a[4].v + (int)a[1].v;
  }();
  std::printf("n=%d\n", n);
  std::array<P,3> b{{{2,'x'},{1,'y'},{0,'z'}}};
  std::stable_sort(b.begin(), b.end(), [](const P&x, const P&y){return x.k<y.k;});
  std::printf("%c%c%c\n", b[0].v, b[1].v, b[2].v);
}
