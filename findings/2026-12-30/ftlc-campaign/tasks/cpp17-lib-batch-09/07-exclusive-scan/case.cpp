// std::exclusive_scan (C++17, P0024R2, [exclusive.scan])
// why: exclusive prefix scan = partial_sum shifted right, seeded by init; reorderable.
#include <numeric>
#include <functional>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4}, o(4,0);
  std::exclusive_scan(v.begin(), v.end(), o.begin(), 0);
  std::printf("e=%d,%d,%d,%d\n", o[0],o[1],o[2],o[3]);
  std::exclusive_scan(v.begin(), v.end(), o.begin(), 100, std::plus<int>());
  std::printf("init=%d,%d,%d,%d\n", o[0],o[1],o[2],o[3]);
  std::exclusive_scan(v.begin(), v.end(), o.begin(), 5, std::multiplies<int>());
  std::printf("mul=%d,%d,%d,%d\n", o[0],o[1],o[2],o[3]);
  std::vector<std::string> s{"a","b","c"}, t(3);
  std::exclusive_scan(s.begin(), s.end(), t.begin(), std::string("z"));
  std::printf("str=%s,%s,%s\n", t[0].c_str(), t[1].c_str(), t[2].c_str());
  std::vector<int> empty; std::vector<int> out(2,-1);
  std::exclusive_scan(empty.begin(), empty.end(), out.begin(), 7);
  std::printf("empty=%d,%d\n", out[0], out[1]);
  return 0;
}
