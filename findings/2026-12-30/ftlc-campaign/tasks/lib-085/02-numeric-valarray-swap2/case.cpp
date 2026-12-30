// DUPLICATE of lib-082/05-numeric-valarray-swap2 (same page 'numeric/valarray/swap2', re-run in this batch)
// numeric/valarray/swap2 — std::swap(valarray) (C++11 [valarray.special])
#include <valarray>
#include <cstdio>
#include <utility>
int main(){
  std::valarray<int> a{1,2,3}, b{4,5};
  std::swap(a,b);
  std::printf("a=%zu:%d b=%zu:%d\n", a.size(), a[0], b.size(), b[2]);
  using std::swap; swap(a,b);
  std::printf("back=%zu:%d\n", a.size(), a[0]);
  return 0;
}
