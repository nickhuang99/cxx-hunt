#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  // repeat with non-default-constructible, move-only-ish element
  struct ND { int v; explicit ND(int x):v(x){} ND(const ND&)=default; };
  auto r = std::views::repeat(ND{5}, 2);
  int s=0; for (auto& x: r) s+=x.v;
  // zip_transform with 0 ranges is ill-formed; check 1-range requires transformation
  // adjacent<1>
  std::vector<int> v{1,2,3};
  auto a1 = std::views::adjacent<1>(v);
  std::printf("s=%d a1=%zu %d\n", s, a1.size(), std::get<0>(a1[0]));
  return 0;
}
