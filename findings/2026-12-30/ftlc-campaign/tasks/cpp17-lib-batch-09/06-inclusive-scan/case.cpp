// std::inclusive_scan (C++17, P0024R2, [inclusive.scan])
// why: prefix sums with a binary op (reorderable for parallel); partial_sum is sequential-only.
#include <numeric>
#include <functional>
#include <vector>
#include <string>
#include <cstdio>
int main(){
  std::vector<int> v{1,2,3,4,5}, o(5,0);
  std::inclusive_scan(v.begin(), v.end(), o.begin());
  std::printf("i=%d,%d,%d,%d,%d\n", o[0],o[1],o[2],o[3],o[4]);
  std::inclusive_scan(v.begin(), v.end(), o.begin(), std::plus<int>(), 5);
  std::printf("init=%d,%d,%d,%d,%d\n", o[0],o[1],o[2],o[3],o[4]);
  std::inclusive_scan(v.begin(), v.end(), o.begin(), std::minus<int>());
  std::printf("sub=%d,%d,%d,%d,%d\n", o[0],o[1],o[2],o[3],o[4]);
  std::vector<std::string> s{"a","b","c"}, t(3);
  std::inclusive_scan(s.begin(), s.end(), t.begin());
  std::printf("str=%s,%s,%s\n", t[0].c_str(), t[1].c_str(), t[2].c_str());
  return 0;
}
